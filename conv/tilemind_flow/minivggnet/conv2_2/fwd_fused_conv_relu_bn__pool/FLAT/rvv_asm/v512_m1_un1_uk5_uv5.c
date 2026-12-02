#include <math.h>
#include <stddef.h>
#include <stdint.h>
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
for(t2 = 0;t2 <= 1;t2++){
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl1; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "memory");
}
t5+=(int)rv_vl1*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl3; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl3) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
}
t5+=(int)rv_vl3*1;
}
}
for(t4 = 0;t4 <= 15;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 4);t5 += 5){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl5; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl5) : "r"((size_t)((size_t)(((287)-t9)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 3])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 3][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 4])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 4][t9]) : "memory");
}
t9+=(int)rv_vl5*1;
}
}
{
long v_origin;
size_t rv_region11_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region11_vl) : "r"((size_t)(16)) : "memory");
for(v_origin=0;v_origin<=(0)+160;v_origin+=80){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t7][t5][v_origin + 16]) : "v5", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 16]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 16]) : "v7", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 16]) : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 16]) : "v9", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t7][t5][v_origin + 32]) : "v10", "memory");
asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 32]) : "v11", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 32]) : "v12", "memory");
asm volatile("vle32.v v13, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 32]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 32]) : "v14", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&O[t7][t5][v_origin + 48]) : "v15", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 48]) : "v16", "memory");
asm volatile("vle32.v v17, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 48]) : "v17", "memory");
asm volatile("vle32.v v18, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 48]) : "v18", "memory");
asm volatile("vle32.v v19, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 48]) : "v19", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&O[t7][t5][v_origin + 64]) : "v20", "memory");
asm volatile("vle32.v v21, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 64]) : "v21", "memory");
asm volatile("vle32.v v22, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 64]) : "v22", "memory");
asm volatile("vle32.v v23, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 64]) : "v23", "memory");
asm volatile("vle32.v v24, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 64]) : "v24", "memory");
for(t9 = 0;t9 <= 63;t9++){
asm volatile("vle32.v v25, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin]) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin]) : "v26", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin]) : "v25", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)]) : "v26", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v0, v0, v27" :  :  : "v0", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v1, v1, v27" :  :  : "v1", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v2, v2, v27" :  :  : "v2", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v3, v3, v27" :  :  : "v3", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v4, v4, v27" :  :  : "v4", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)]) : "v25", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)]) : "v26", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)]) : "v25", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v5, v5, v27" :  :  : "v5", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v6, v6, v27" :  :  : "v6", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v7, v7, v27" :  :  : "v7", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v8, v8, v27" :  :  : "v8", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v9, v9, v27" :  :  : "v9", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)]) : "v26", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)]) : "v25", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 48)]) : "v26", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v10, v10, v27" :  :  : "v10", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v11, v11, v27" :  :  : "v11", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v12, v12, v27" :  :  : "v12", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v13, v13, v27" :  :  : "v13", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v14, v14, v27" :  :  : "v14", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 48)]) : "v25", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 48)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 48)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 48)]) : "v26", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 48)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 48)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 64)]) : "v25", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 48)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 48)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v15, v15, v27" :  :  : "v15", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v16, v16, v27" :  :  : "v16", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v17, v17, v27" :  :  : "v17", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v18, v18, v27" :  :  : "v18", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v19, v19, v27" :  :  : "v19", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 64)]) : "v26", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 64)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 64)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 64)]) : "v25", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 64)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
asm volatile("vfslide1down.vf v26, v26, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 64)]+rv_region11_vl-1)) : "v26", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v26, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 64)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
asm volatile("vfslide1down.vf v25, v25, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 64)]+rv_region11_vl-1)) : "v25", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v20, v20, v27" :  :  : "v20", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v21, v21, v27" :  :  : "v21", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v22, v22, v27" :  :  : "v22", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v23, v23, v27" :  :  : "v23", "memory");
asm volatile("vfmul.vf v27, v25, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v27", "memory");
asm volatile("vfadd.vv v24, v24, v27" :  :  : "v24", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin]) : "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t7][t5][v_origin + 16]) : "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 16]) : "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 16]) : "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 16]) : "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 16]) : "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t7][t5][v_origin + 32]) : "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 32]) : "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 32]) : "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 32]) : "memory");
asm volatile("vse32.v v14, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 32]) : "memory");
asm volatile("vse32.v v15, (%0)" :  : "r"(&O[t7][t5][v_origin + 48]) : "memory");
asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 48]) : "memory");
asm volatile("vse32.v v17, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 48]) : "memory");
asm volatile("vse32.v v18, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 48]) : "memory");
asm volatile("vse32.v v19, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 48]) : "memory");
asm volatile("vse32.v v20, (%0)" :  : "r"(&O[t7][t5][v_origin + 64]) : "memory");
asm volatile("vse32.v v21, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 64]) : "memory");
asm volatile("vse32.v v22, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 64]) : "memory");
asm volatile("vse32.v v23, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 64]) : "memory");
asm volatile("vse32.v v24, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 64]) : "memory");
}
v_origin=(0)+240;
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t7][t5][v_origin + 16]) : "v5", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 16]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 16]) : "v7", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 16]) : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 16]) : "v9", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t7][t5][v_origin + 32]) : "v10", "memory");
asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 32]) : "v11", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 32]) : "v12", "memory");
asm volatile("vle32.v v13, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 32]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 32]) : "v14", "memory");
for(t9 = 0;t9 <= 63;t9++){
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin]) : "v16", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region11_vl-1)) : "v16", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region11_vl-1)) : "v16", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)]) : "v16", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v0, v0, v17" :  :  : "v0", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v1, v1, v17" :  :  : "v1", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v2, v2, v17" :  :  : "v2", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v3, v3, v17" :  :  : "v3", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v4, v4, v17" :  :  : "v4", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)]) : "v15", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region11_vl-1)) : "v16", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region11_vl-1)) : "v16", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)]) : "v16", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)]) : "v15", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region11_vl-1)) : "v16", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region11_vl-1)) : "v16", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v5, v5, v17" :  :  : "v5", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v6, v6, v17" :  :  : "v6", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v7, v7, v17" :  :  : "v7", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v8, v8, v17" :  :  : "v8", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v9, v9, v17" :  :  : "v9", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)]) : "v16", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)]) : "v15", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region11_vl-1)) : "v16", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region11_vl-1)) : "v16", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v16, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region11_vl-1)) : "v15", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v10, v10, v17" :  :  : "v10", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v11, v11, v17" :  :  : "v11", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v12, v12, v17" :  :  : "v12", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 3][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v13, v13, v17" :  :  : "v13", "memory");
asm volatile("vfmul.vf v17, v15, %0" :  : "f"(W[t5 + 4][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v17", "memory");
asm volatile("vfadd.vv v14, v14, v17" :  :  : "v14", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin]) : "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t7][t5][v_origin + 16]) : "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 16]) : "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 16]) : "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 16]) : "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 16]) : "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t7][t5][v_origin + 32]) : "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t7][t5 + 1][v_origin + 32]) : "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t7][t5 + 2][v_origin + 32]) : "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&O[t7][t5 + 3][v_origin + 32]) : "memory");
asm volatile("vse32.v v14, (%0)" :  : "r"(&O[t7][t5 + 4][v_origin + 32]) : "memory");
}
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl12; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl12) : "r"((size_t)((size_t)(((287)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 3][t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 3][t9]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 4][t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 4][t9]) : "memory");
}
t9+=(int)rv_vl12*1;
}
}
{
long v_origin;
size_t rv_region33_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region33_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(bn_sum[t5 + 3]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(bn_sum[t5 + 4]) : "v4", "memory");
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&R[t7][t5][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&R[t7][t5 + 1][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&R[t7][t5 + 2][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&R[t7][t5 + 3][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v2, v5, v2" :  :  : "v2", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&R[t7][t5 + 4][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v3, v6, v3" :  :  : "v3", "memory");
asm volatile("vfredosum.vs v4, v5, v4" :  :  : "v4", "memory");
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(bn_sum[t5 + 3]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(bn_sum[t5 + 4]) :  : "memory");
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl34; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl34) : "r"((size_t)((size_t)(((287)-t9)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9]) : "memory");
}
t9+=(int)rv_vl34*1;
}
}
{
long v_origin;
size_t rv_region36_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region36_vl) : "r"((size_t)(16)) : "memory");
for(v_origin=0;v_origin<=(0)+160;v_origin+=80){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][v_origin + 16]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t7][t5][v_origin + 32]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t7][t5][v_origin + 48]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t7][t5][v_origin + 64]) : "v4", "memory");
for(t9 = 0;t9 <= 63;t9++){
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin]) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin]) : "v6", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin]) : "v5", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)]) : "v6", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v0, v0, v7" :  :  : "v0", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)]) : "v5", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)]) : "v6", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)]) : "v5", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v1, v1, v7" :  :  : "v1", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)]) : "v6", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)]) : "v5", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 48)]) : "v6", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v2, v2, v7" :  :  : "v2", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 48)]) : "v5", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 48)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 48)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 48)]) : "v6", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 48)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 48)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 64)]) : "v5", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 48)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 48)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v3, v3, v7" :  :  : "v3", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 64)]) : "v6", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 64)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 64)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 64)]) : "v5", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 64)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 64)]+rv_region36_vl-1)) : "v6", "memory");
asm volatile("vfmul.vf v7, v6, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 64)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 64)]+rv_region36_vl-1)) : "v5", "memory");
asm volatile("vfmul.vf v7, v5, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v7", "memory");
asm volatile("vfadd.vv v4, v4, v7" :  :  : "v4", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][v_origin + 16]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t7][t5][v_origin + 32]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t7][t5][v_origin + 48]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t7][t5][v_origin + 64]) : "memory");
}
v_origin=(0)+240;
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][v_origin + 16]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t7][t5][v_origin + 32]) : "v2", "memory");
for(t9 = 0;t9 <= 63;t9++){
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin]) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin]) : "v4", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin]) : "v3", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region36_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region36_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)]) : "v4", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)]) : "v3", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region36_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region36_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)]) : "v4", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)]) : "v3", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region36_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region36_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)]) : "v4", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)]) : "v3", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region36_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region36_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region36_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][v_origin + 16]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t7][t5][v_origin + 32]) : "memory");
}
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl37; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl37) : "r"((size_t)((size_t)(((287)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9]) : "memory");
}
t9+=(int)rv_vl37*1;
}
}
{
long v_origin;
size_t rv_region42_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region42_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl43; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl43) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
}
t5+=(int)rv_vl43*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl47; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl47) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f - 0.1f)) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_running_mean[t5]) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.1f)) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
asm volatile("vfmul.vv v4, v1, v2" :  :  : "v4", "memory");
asm volatile("vfadd.vv v1, v3, v4" :  :  : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_running_mean[t5]) : "memory");
}
t5+=(int)rv_vl47*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region55_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region55_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sqsum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sqsum[t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(bn_sqsum[t5 + 3]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(bn_sqsum[t5 + 4]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(bn_sqsum[t5 + 5]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(bn_sqsum[t5 + 6]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(bn_sqsum[t5 + 7]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(bn_sqsum[t5 + 8]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(bn_sqsum[t5 + 9]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(bn_sqsum[t5 + 10]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(bn_sqsum[t5 + 11]) : "v11", "memory");
asm volatile("vfmv.s.f v12, %0" :  : "f"(bn_sqsum[t5 + 12]) : "v12", "memory");
asm volatile("vfmv.s.f v13, %0" :  : "f"(bn_sqsum[t5 + 13]) : "v13", "memory");
asm volatile("vfmv.s.f v14, %0" :  : "f"(bn_sqsum[t5 + 14]) : "v14", "memory");
asm volatile("vfmv.s.f v15, %0" :  : "f"(bn_sqsum[t5 + 15]) : "v15", "memory");
asm volatile("vfmv.s.f v16, %0" :  : "f"(bn_sqsum[t5 + 16]) : "v16", "memory");
asm volatile("vfmv.s.f v17, %0" :  : "f"(bn_sqsum[t5 + 17]) : "v17", "memory");
asm volatile("vfmv.s.f v18, %0" :  : "f"(bn_sqsum[t5 + 18]) : "v18", "memory");
asm volatile("vfmv.s.f v19, %0" :  : "f"(bn_sqsum[t5 + 19]) : "v19", "memory");
asm volatile("vfmv.s.f v20, %0" :  : "f"(bn_sqsum[t5 + 20]) : "v20", "memory");
asm volatile("vfmv.s.f v21, %0" :  : "f"(bn_sqsum[t5 + 21]) : "v21", "memory");
asm volatile("vfmv.s.f v22, %0" :  : "f"(bn_sqsum[t5 + 22]) : "v22", "memory");
asm volatile("vfmv.s.f v23, %0" :  : "f"(bn_sqsum[t5 + 23]) : "v23", "memory");
asm volatile("vfmv.s.f v24, %0" :  : "f"(bn_sqsum[t5 + 24]) : "v24", "memory");
asm volatile("vfmv.s.f v25, %0" :  : "f"(bn_sqsum[t5 + 25]) : "v25", "memory");
asm volatile("vfmv.s.f v26, %0" :  : "f"(bn_sqsum[t5 + 26]) : "v26", "memory");
asm volatile("vfmv.s.f v27, %0" :  : "f"(bn_sqsum[t5 + 27]) : "v27", "memory");
asm volatile("vfmv.s.f v28, %0" :  : "f"(bn_sqsum[t5 + 28]) : "v28", "memory");
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 1][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 1]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 2][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 2]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 3][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 3]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 4][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 4]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 5][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 5]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 6][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 6]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 7][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 7]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 8][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 8]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 9][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 9]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 10][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 10]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 11][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 11]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 12][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 12]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 13][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 13]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 14][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 14]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 15][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 15]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 16][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 16]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 17][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 17]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 18][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 18]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 19][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 19]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 20][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 20]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 21][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 21]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 22][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 22]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 23][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 23]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 24][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 24]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 25][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 25]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 26][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 26]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 27][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 27]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 28][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v27, v31, v27" :  :  : "v27", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 28]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v28, v31, v28" :  :  : "v28", "memory");
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sqsum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sqsum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sqsum[t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(bn_sqsum[t5 + 3]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(bn_sqsum[t5 + 4]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(bn_sqsum[t5 + 5]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(bn_sqsum[t5 + 6]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(bn_sqsum[t5 + 7]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(bn_sqsum[t5 + 8]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(bn_sqsum[t5 + 9]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(bn_sqsum[t5 + 10]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(bn_sqsum[t5 + 11]) :  : "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(bn_sqsum[t5 + 12]) :  : "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(bn_sqsum[t5 + 13]) :  : "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(bn_sqsum[t5 + 14]) :  : "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(bn_sqsum[t5 + 15]) :  : "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(bn_sqsum[t5 + 16]) :  : "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(bn_sqsum[t5 + 17]) :  : "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(bn_sqsum[t5 + 18]) :  : "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(bn_sqsum[t5 + 19]) :  : "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(bn_sqsum[t5 + 20]) :  : "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(bn_sqsum[t5 + 21]) :  : "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(bn_sqsum[t5 + 22]) :  : "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(bn_sqsum[t5 + 23]) :  : "memory");
asm volatile("vfmv.f.s %0, v24" : "=f"(bn_sqsum[t5 + 24]) :  : "memory");
asm volatile("vfmv.f.s %0, v25" : "=f"(bn_sqsum[t5 + 25]) :  : "memory");
asm volatile("vfmv.f.s %0, v26" : "=f"(bn_sqsum[t5 + 26]) :  : "memory");
asm volatile("vfmv.f.s %0, v27" : "=f"(bn_sqsum[t5 + 27]) :  : "memory");
asm volatile("vfmv.f.s %0, v28" : "=f"(bn_sqsum[t5 + 28]) :  : "memory");
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region56_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region56_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 - 31][t5][(3 * t9) + v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfsub.vf v3, v1, %0" :  : "f"(bn_mean[t5]) : "v3", "memory");
asm volatile("vfmul.vv v3, v3, v3" :  :  : "v3", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sqsum[t5]) :  : "memory");
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl57; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl57) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
}
t5+=(int)rv_vl57*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(15)){
size_t rv_vl61; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl61) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][(18 * t7) + t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][t7][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][t7][t9]) : "memory");
}
t9+=(int)rv_vl61*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl71; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl71) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f - 0.1f)) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_running_var[t5]) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.1f)) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_var[t5]) : "v2", "memory");
asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(((float) 8192) / (((float) 8192) - 1.0f))) : "v4", "memory");
asm volatile("vfmul.vv v5, v2, v4" :  :  : "v5", "memory");
asm volatile("vfmul.vv v2, v1, v5" :  :  : "v2", "memory");
asm volatile("vfadd.vv v1, v3, v2" :  :  : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_running_var[t5]) : "memory");
}
t5+=(int)rv_vl71*1;
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
;
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl81; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl81) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][(18 * t9) + t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[t7 - 62][t5][t9][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[t7 - 62][t5][t9][t11]) : "memory");
}
t11+=(int)rv_vl81*1;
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
for(t8 = 0;t8 <= 1;t8++){
for(t9 = 0;t9 <= 31;t9++){
for(t11 = 0;t11 <= 63;t11++){
for(t13 = 0;t13 <= 7;t13++){
{
t15 = 4 * t8;
while(t15<=((4 * t8) + 3)){
size_t rv_vl91; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl91) : "r"((size_t)((size_t)((((4 * t8) + 3)-t15)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t9][t11][2 * t13][2 * t15]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t9][t11][(2 * t13) + 1][2 * t15]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t9][t11][2 * t13][(2 * t15) + 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t9][t11][(2 * t13) + 1][(2 * t15) + 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&P[t9][t11][t13][t15]) : "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t9][t11][2 * t13][2 * t15]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t9][t11][(2 * t13) + 1][2 * t15]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[t9][t11][2 * t13][(2 * t15) + 1]), "r"((ptrdiff_t)(8)) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[t9][t11][(2 * t13) + 1][(2 * t15) + 1]), "r"((ptrdiff_t)(8)) : "v4", "memory");
asm volatile("vmfle.vv v31, v4, v1" :  :  : "v31", "memory");
asm volatile("vmand.mm v30, v29, v31" :  :  : "v30", "memory");
asm volatile("vmv.v.x v1, %0" :  : "r"((int32_t)(0)) : "v1", "memory");
asm volatile("vmfle.vv v31, v3, v2" :  :  : "v31", "memory");
asm volatile("vmfle.vv v29, v4, v2" :  :  : "v29", "memory");
asm volatile("vmand.mm v28, v31, v29" :  :  : "v28", "memory");
asm volatile("vmv.v.x v2, %0" :  : "r"((int32_t)(2)) : "v2", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmv.v.x v3, %0" :  : "r"((int32_t)(1)) : "v3", "memory");
asm volatile("vmv.v.x v4, %0" :  : "r"((int32_t)(3)) : "v4", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v5, v4, v3, v0" :  :  : "v0", "v5", "memory");
asm volatile("vmmv.m v0, v28\n\tvmerge.vvm v3, v5, v2, v0" :  :  : "v0", "v3", "memory");
asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v2, v3, v1, v0" :  :  : "v0", "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[t9][t11][t13][t15]) : "memory");
}
t15+=(int)rv_vl91*1;
}
}
}
}
}
}
}
}

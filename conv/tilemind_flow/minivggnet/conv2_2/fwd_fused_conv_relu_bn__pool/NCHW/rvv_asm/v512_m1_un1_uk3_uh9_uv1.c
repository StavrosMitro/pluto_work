#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];
float R[32][64][16][16];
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 8);t9 += 9){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl5; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl5) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 1][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 1][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 1][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 2][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 2][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 2][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 3][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 3][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 3][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 4][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 4][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 4][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 5][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 5][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 5][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 6][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 6][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 6][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 7][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 7][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 7][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 8][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 8][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 8][t11]) : "memory");
}
t11+=(int)rv_vl5*1;
}
}
{
long v_origin;
size_t rv_region33_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region33_vl) : "r"((size_t)(16)) : "memory");
for(v_origin=0;v_origin<=(0)+0;v_origin+=16){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t7][t5 + 2][t9][v_origin]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t7][t5][t9 + 1][v_origin]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 1][v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 1][v_origin]) : "v5", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t7][t5][t9 + 2][v_origin]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 2][v_origin]) : "v7", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 2][v_origin]) : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t7][t5][t9 + 3][v_origin]) : "v9", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 3][v_origin]) : "v10", "memory");
asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 3][v_origin]) : "v11", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t7][t5][t9 + 4][v_origin]) : "v12", "memory");
asm volatile("vle32.v v13, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 4][v_origin]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 4][v_origin]) : "v14", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&O[t7][t5][t9 + 5][v_origin]) : "v15", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 5][v_origin]) : "v16", "memory");
asm volatile("vle32.v v17, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 5][v_origin]) : "v17", "memory");
asm volatile("vle32.v v18, (%0)" :  : "r"(&O[t7][t5][t9 + 6][v_origin]) : "v18", "memory");
asm volatile("vle32.v v19, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 6][v_origin]) : "v19", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 6][v_origin]) : "v20", "memory");
asm volatile("vle32.v v21, (%0)" :  : "r"(&O[t7][t5][t9 + 7][v_origin]) : "v21", "memory");
asm volatile("vle32.v v22, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 7][v_origin]) : "v22", "memory");
asm volatile("vle32.v v23, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 7][v_origin]) : "v23", "memory");
asm volatile("vle32.v v24, (%0)" :  : "r"(&O[t7][t5][t9 + 8][v_origin]) : "v24", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 8][v_origin]) : "v25", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 8][v_origin]) : "v26", "memory");
for(t11 = 0;t11 <= 63;t11++){
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v0, v0, v29" :  :  : "v0", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v1, v1, v29" :  :  : "v1", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v2, v2, v29" :  :  : "v2", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v3, v3, v29" :  :  : "v3", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v4, v4, v29" :  :  : "v4", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v5, v5, v29" :  :  : "v5", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v6, v6, v29" :  :  : "v6", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v7, v7, v29" :  :  : "v7", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v8, v8, v29" :  :  : "v8", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v9, v9, v29" :  :  : "v9", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v10, v10, v29" :  :  : "v10", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v11, v11, v29" :  :  : "v11", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v12, v12, v29" :  :  : "v12", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v13, v13, v29" :  :  : "v13", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v14, v14, v29" :  :  : "v14", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v15, v15, v29" :  :  : "v15", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v16, v16, v29" :  :  : "v16", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v17, v17, v29" :  :  : "v17", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v18, v18, v29" :  :  : "v18", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v19, v19, v29" :  :  : "v19", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v20, v20, v29" :  :  : "v20", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v21, v21, v29" :  :  : "v21", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v27", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v22, v22, v29" :  :  : "v22", "memory");
asm volatile("vfmul.vf v29, v28, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v23, v23, v29" :  :  : "v23", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v24, v24, v29" :  :  : "v24", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v25, v25, v29" :  :  : "v25", "memory");
asm volatile("vfmul.vf v29, v27, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v29", "memory");
asm volatile("vfadd.vv v26, v26, v29" :  :  : "v26", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t7][t5 + 2][t9][v_origin]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t7][t5][t9 + 1][v_origin]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 1][v_origin]) : "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 1][v_origin]) : "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t7][t5][t9 + 2][v_origin]) : "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 2][v_origin]) : "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 2][v_origin]) : "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t7][t5][t9 + 3][v_origin]) : "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 3][v_origin]) : "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 3][v_origin]) : "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t7][t5][t9 + 4][v_origin]) : "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 4][v_origin]) : "memory");
asm volatile("vse32.v v14, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 4][v_origin]) : "memory");
asm volatile("vse32.v v15, (%0)" :  : "r"(&O[t7][t5][t9 + 5][v_origin]) : "memory");
asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 5][v_origin]) : "memory");
asm volatile("vse32.v v17, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 5][v_origin]) : "memory");
asm volatile("vse32.v v18, (%0)" :  : "r"(&O[t7][t5][t9 + 6][v_origin]) : "memory");
asm volatile("vse32.v v19, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 6][v_origin]) : "memory");
asm volatile("vse32.v v20, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 6][v_origin]) : "memory");
asm volatile("vse32.v v21, (%0)" :  : "r"(&O[t7][t5][t9 + 7][v_origin]) : "memory");
asm volatile("vse32.v v22, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 7][v_origin]) : "memory");
asm volatile("vse32.v v23, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 7][v_origin]) : "memory");
asm volatile("vse32.v v24, (%0)" :  : "r"(&O[t7][t5][t9 + 8][v_origin]) : "memory");
asm volatile("vse32.v v25, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 8][v_origin]) : "memory");
asm volatile("vse32.v v26, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 8][v_origin]) : "memory");
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl34; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl34) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 1][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 1][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 1][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9 + 1][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 1][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9 + 1][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 2][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 2][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 2][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9 + 2][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 2][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9 + 2][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 3][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 3][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 3][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9 + 3][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 3][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9 + 3][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 4][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 4][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 4][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9 + 4][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 4][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9 + 4][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 5][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 5][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 5][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9 + 5][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 5][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9 + 5][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 6][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 6][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 6][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9 + 6][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 6][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9 + 6][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 7][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 7][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 7][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9 + 7][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 7][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9 + 7][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 8][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 8][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9 + 8][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9 + 8][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9 + 8][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9 + 8][t11]) : "memory");
}
t11+=(int)rv_vl34*1;
}
}
{
long v_origin;
size_t rv_region143_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region143_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
{
long v_origin;
size_t rv_region144_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region144_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9 + 1][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9 + 1][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9 + 1][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
{
long v_origin;
size_t rv_region145_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region145_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9 + 2][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9 + 2][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9 + 2][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
{
long v_origin;
size_t rv_region146_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region146_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9 + 3][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9 + 3][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9 + 3][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
{
long v_origin;
size_t rv_region147_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region147_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9 + 4][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9 + 4][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9 + 4][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
{
long v_origin;
size_t rv_region148_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region148_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9 + 5][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9 + 5][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9 + 5][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
{
long v_origin;
size_t rv_region149_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region149_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9 + 6][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9 + 6][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9 + 6][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
{
long v_origin;
size_t rv_region150_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region150_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9 + 7][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9 + 7][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9 + 7][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
{
long v_origin;
size_t rv_region151_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region151_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5][t9 + 8][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t5 + 1][t9 + 8][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&R[t7][t5 + 2][t9 + 8][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfredosum.vs v1, v4, v1" :  :  : "v1", "memory");
asm volatile("vfredosum.vs v2, v3, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl152; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl152) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 1])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5 + 2])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9][t11]) : "memory");
}
t11+=(int)rv_vl152*1;
}
}
{
long v_origin;
size_t rv_region156_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region156_vl) : "r"((size_t)(16)) : "memory");
for(v_origin=0;v_origin<=(0)+0;v_origin+=16){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t7][t5 + 2][t9][v_origin]) : "v2", "memory");
for(t11 = 0;t11 <= 63;t11++){
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v4", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]+rv_region156_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]+rv_region156_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v3", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]+rv_region156_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]+rv_region156_vl-1)) : "v4", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v4, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]+rv_region156_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]+rv_region156_vl-1)) : "v3", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v0, v0, v5" :  :  : "v0", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v1, v1, v5" :  :  : "v1", "memory");
asm volatile("vfmul.vf v5, v3, %0" :  : "f"(W[t5 + 2][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v5", "memory");
asm volatile("vfadd.vv v2, v2, v5" :  :  : "v2", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t7][t5 + 2][t9][v_origin]) : "memory");
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl157; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl157) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 1][t9][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 1][t9][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5 + 2][t9][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5 + 2][t9][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7][t5][t9][t11]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7][t5 + 1][t9][t11]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7][t5 + 2][t9][t11]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t11+=(int)rv_vl157*1;
}
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 8);t9 += 9){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl173; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl173) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 1][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 2][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 3][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 4][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 5][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 6][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 7][t11]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 8][t11]) : "memory");
}
t11+=(int)rv_vl173*1;
}
}
{
long v_origin;
size_t rv_region183_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region183_vl) : "r"((size_t)(16)) : "memory");
for(v_origin=0;v_origin<=(0)+0;v_origin+=16){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 1][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t7][t5][t9 + 2][v_origin]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t7][t5][t9 + 3][v_origin]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t7][t5][t9 + 4][v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t7][t5][t9 + 5][v_origin]) : "v5", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t7][t5][t9 + 6][v_origin]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t7][t5][t9 + 7][v_origin]) : "v7", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t7][t5][t9 + 8][v_origin]) : "v8", "memory");
for(t11 = 0;t11 <= 63;t11++){
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v0, v0, v11" :  :  : "v0", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v1, v1, v11" :  :  : "v1", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v2, v2, v11" :  :  : "v2", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v3, v3, v11" :  :  : "v3", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v4, v4, v11" :  :  : "v4", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v5, v5, v11" :  :  : "v5", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v6, v6, v11" :  :  : "v6", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t7][t11][((t9 + 7) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v10", "memory");
asm volatile("vfmul.vf v11, v10, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v7, v7, v11" :  :  : "v7", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t7][t11][((t9 + 8) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]) : "v9", "memory");
asm volatile("vfmul.vf v11, v9, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v11", "memory");
asm volatile("vfadd.vv v8, v8, v11" :  :  : "v8", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 1][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t7][t5][t9 + 2][v_origin]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t7][t5][t9 + 3][v_origin]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t7][t5][t9 + 4][v_origin]) : "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t7][t5][t9 + 5][v_origin]) : "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t7][t5][t9 + 6][v_origin]) : "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t7][t5][t9 + 7][v_origin]) : "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t7][t5][t9 + 8][v_origin]) : "memory");
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl184; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl184) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 1][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 1][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 2][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 2][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 3][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 3][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 4][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 4][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 5][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 5][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 6][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 6][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 7][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 7][t11]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9 + 8][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9 + 8][t11]) : "memory");
}
t11+=(int)rv_vl184*1;
}
}
{
long v_origin;
size_t rv_region221_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region221_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
{
long v_origin;
size_t rv_region222_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region222_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9 + 1][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
{
long v_origin;
size_t rv_region223_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region223_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9 + 2][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
{
long v_origin;
size_t rv_region224_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region224_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9 + 3][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
{
long v_origin;
size_t rv_region225_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region225_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9 + 4][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
{
long v_origin;
size_t rv_region226_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region226_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9 + 5][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
{
long v_origin;
size_t rv_region227_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region227_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9 + 6][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
{
long v_origin;
size_t rv_region228_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region228_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9 + 7][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
{
long v_origin;
size_t rv_region229_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region229_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t5][t9 + 8][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl230; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl230) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9][t11]) : "memory");
}
t11+=(int)rv_vl230*1;
}
}
{
long v_origin;
size_t rv_region232_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region232_vl) : "r"((size_t)(16)) : "memory");
for(v_origin=0;v_origin<=(0)+0;v_origin+=16){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "v0", "memory");
for(t11 = 0;t11 <= 63;t11++){
asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin]) : "v1", "memory");
asm volatile("vfmul.vf v3, v1, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin]) : "v2", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]+rv_region232_vl-1)) : "v1", "memory");
asm volatile("vfmul.vf v3, v1, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]+rv_region232_vl-1)) : "v1", "memory");
asm volatile("vfmul.vf v3, v1, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
asm volatile("vfmul.vf v3, v2, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin]) : "v1", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]+rv_region232_vl-1)) : "v2", "memory");
asm volatile("vfmul.vf v3, v2, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]+rv_region232_vl-1)) : "v2", "memory");
asm volatile("vfmul.vf v3, v2, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
asm volatile("vfmul.vf v3, v1, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]+rv_region232_vl-1)) : "v1", "memory");
asm volatile("vfmul.vf v3, v1, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]+rv_region232_vl-1)) : "v1", "memory");
asm volatile("vfmul.vf v3, v1, %0" :  : "f"(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]) : "v3", "memory");
asm volatile("vfadd.vv v0, v0, v3" :  :  : "v0", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "memory");
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl233; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl233) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t7][t5][t9][t11]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(0.0f)) : "v2", "memory");
asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t7][t5][t9][t11]) : "memory");
asm volatile("vfmv.s.f v1, %0\n\tvfredosum.vs v1, v3, v1\n\tvfmv.f.s %0, v1" : "+f"(bn_sum[t5]) :  : "v1", "memory");
}
t11+=(int)rv_vl233*1;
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
size_t rv_vl238; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl238) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
}
t5+=(int)rv_vl238*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl242; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl242) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl242*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region250_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region250_vl) : "r"((size_t)(16)) : "memory");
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
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 1][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 1]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 2][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 2]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 3][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 3]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 4][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 4]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 5][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 5]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 6][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 6]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 7][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 7]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 8][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 8]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 9][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 9]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 10][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 10]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 11][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 11]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 12][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 12]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 13][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 13]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 14][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 14]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 15][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 15]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 16][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 16]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 17][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 17]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 18][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 18]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 19][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 19]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 20][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 20]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 21][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 21]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 22][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 22]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 23][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 23]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 24][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 24]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 25][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 25]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 26][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 26]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 27][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 27]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t5 + 28][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v29", "memory");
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
size_t rv_region251_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region251_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 - 31][t5][t9 - 15][v_origin - 15]), "r"((ptrdiff_t)(0)) : "v1", "memory");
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
size_t rv_vl252; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl252) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
}
t5+=(int)rv_vl252*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl256; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl256) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_invstd[0][t5]) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "memory");
}
t5+=(int)rv_vl256*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl262; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl262) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_gamma[t5]) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_beta[t5]) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "memory");
}
t5+=(int)rv_vl262*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl268; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl268) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl268*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl278; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl278) : "r"((size_t)((size_t)((((2 * t4) + 1)-t7)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][0][t7 - 30]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][0][t7 - 30]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][0][t7 - 30]) : "memory");
}
t7+=(int)rv_vl278*1;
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
size_t rv_vl288; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl288) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][t7 - 30][t9 - 30]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][t7 - 30][t9 - 30]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][t7 - 30][t9 - 30]) : "memory");
}
t9+=(int)rv_vl288*1;
}
}
}
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
;
for(t9 = 30;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl298; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl298) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][t9 - 30][t11 - 30]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[t7 - 62][t5][t9 - 30][t11 - 30]) : "memory");
}
t11+=(int)rv_vl298*1;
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
size_t rv_vl308; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl308) : "r"((size_t)((size_t)((((4 * t8) + 3)-t15)/1+1))) : "memory");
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
t15+=(int)rv_vl308*1;
}
}
}
}
}
}
}
}

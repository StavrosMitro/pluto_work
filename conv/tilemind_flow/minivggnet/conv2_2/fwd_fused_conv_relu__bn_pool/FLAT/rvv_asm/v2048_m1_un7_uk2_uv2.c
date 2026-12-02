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
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 3;t2++){
for(t9 = 8 * t2;t9 <= ((8 * t2) + 7);t9++){
for(t11 = 0;t11 <= 63;t11++){
{
t13 = 0;
while(t13<=(287)){
size_t rv_vl1; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((size_t)(((287)-t13)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t11])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t9][t11][t13]) : "memory");
}
t13+=(int)rv_vl1*1;
}
}
}
}
{
for(t9 = 8 * t2;t9 <= (((8 * t2) + 7) - 6);t9 += 7){
for(t11 = 0;t11 <= (63 - 1);t11 += 2){
long v_origin;
size_t rv_region3_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region3_vl) : "r"((size_t)(64)) : "memory");
for(v_origin=0;v_origin<=(0)+128;v_origin+=128){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin]) : "v5", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin]) : "v7", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t9 + 1][t11 + 1][v_origin]) : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t9 + 2][t11 + 1][v_origin]) : "v9", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t9 + 3][t11 + 1][v_origin]) : "v10", "memory");
asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t9 + 4][t11 + 1][v_origin]) : "v11", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t9 + 5][t11 + 1][v_origin]) : "v12", "memory");
asm volatile("vle32.v v13, (%0)" :  : "r"(&O[t9 + 6][t11 + 1][v_origin]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&O[t9][t11][v_origin + 64]) : "v14", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin + 64]) : "v15", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin + 64]) : "v16", "memory");
asm volatile("vle32.v v17, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin + 64]) : "v17", "memory");
asm volatile("vle32.v v18, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin + 64]) : "v18", "memory");
asm volatile("vle32.v v19, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin + 64]) : "v19", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin + 64]) : "v20", "memory");
asm volatile("vle32.v v21, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin + 64]) : "v21", "memory");
asm volatile("vle32.v v22, (%0)" :  : "r"(&O[t9 + 1][t11 + 1][v_origin + 64]) : "v22", "memory");
asm volatile("vle32.v v23, (%0)" :  : "r"(&O[t9 + 2][t11 + 1][v_origin + 64]) : "v23", "memory");
asm volatile("vle32.v v24, (%0)" :  : "r"(&O[t9 + 3][t11 + 1][v_origin + 64]) : "v24", "memory");
asm volatile("vle32.v v25, (%0)" :  : "r"(&O[t9 + 4][t11 + 1][v_origin + 64]) : "v25", "memory");
asm volatile("vle32.v v26, (%0)" :  : "r"(&O[t9 + 5][t11 + 1][v_origin + 64]) : "v26", "memory");
asm volatile("vle32.v v27, (%0)" :  : "r"(&O[t9 + 6][t11 + 1][v_origin + 64]) : "v27", "memory");
for(t13 = 0;t13 <= 63;t13++){
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v1, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v3, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v5, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v7, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v9, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v11, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v28", "memory");
asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v29", "memory");
asm volatile("vfmacc.vf v13, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v13", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v27", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v27", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v27", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v27", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v27", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v27", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v27", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v27", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v14", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v15, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v15", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v16", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v17, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v17", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v18", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v19, %0, v29" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v19", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v20", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v21, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v21", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v22", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v23, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v23", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v24", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v25, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v25", "memory");
asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v28", "memory");
asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v26", "memory");
asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v29", "memory");
asm volatile("vfmacc.vf v27, %0, v29" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v27", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin]) : "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin]) : "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin]) : "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t9 + 1][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t9 + 2][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t9 + 3][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t9 + 4][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t9 + 5][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&O[t9 + 6][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v14, (%0)" :  : "r"(&O[t9][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v15, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v17, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v18, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v19, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v20, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v21, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vse32.v v22, (%0)" :  : "r"(&O[t9 + 1][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vse32.v v23, (%0)" :  : "r"(&O[t9 + 2][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vse32.v v24, (%0)" :  : "r"(&O[t9 + 3][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vse32.v v25, (%0)" :  : "r"(&O[t9 + 4][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vse32.v v26, (%0)" :  : "r"(&O[t9 + 5][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vse32.v v27, (%0)" :  : "r"(&O[t9 + 6][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t9][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&R[t9 + 1][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&R[t9 + 2][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t9 + 3][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&R[t9 + 4][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&R[t9 + 5][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&R[t9 + 6][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&R[t9][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&R[t9 + 1][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&R[t9 + 2][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&R[t9 + 3][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&R[t9 + 4][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v12, v12, %0" :  : "f"(0.0f) : "v12", "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&R[t9 + 5][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v13, v13, %0" :  : "f"(0.0f) : "v13", "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&R[t9 + 6][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v14, v14, %0" :  : "f"(0.0f) : "v14", "memory");
asm volatile("vse32.v v14, (%0)" :  : "r"(&R[t9][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v15, v15, %0" :  : "f"(0.0f) : "v15", "memory");
asm volatile("vse32.v v15, (%0)" :  : "r"(&R[t9 + 1][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v16, v16, %0" :  : "f"(0.0f) : "v16", "memory");
asm volatile("vse32.v v16, (%0)" :  : "r"(&R[t9 + 2][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v17, v17, %0" :  : "f"(0.0f) : "v17", "memory");
asm volatile("vse32.v v17, (%0)" :  : "r"(&R[t9 + 3][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v18, v18, %0" :  : "f"(0.0f) : "v18", "memory");
asm volatile("vse32.v v18, (%0)" :  : "r"(&R[t9 + 4][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v19, v19, %0" :  : "f"(0.0f) : "v19", "memory");
asm volatile("vse32.v v19, (%0)" :  : "r"(&R[t9 + 5][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v20, v20, %0" :  : "f"(0.0f) : "v20", "memory");
asm volatile("vse32.v v20, (%0)" :  : "r"(&R[t9 + 6][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v21, v21, %0" :  : "f"(0.0f) : "v21", "memory");
asm volatile("vse32.v v21, (%0)" :  : "r"(&R[t9][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v22, v22, %0" :  : "f"(0.0f) : "v22", "memory");
asm volatile("vse32.v v22, (%0)" :  : "r"(&R[t9 + 1][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v23, v23, %0" :  : "f"(0.0f) : "v23", "memory");
asm volatile("vse32.v v23, (%0)" :  : "r"(&R[t9 + 2][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v24, v24, %0" :  : "f"(0.0f) : "v24", "memory");
asm volatile("vse32.v v24, (%0)" :  : "r"(&R[t9 + 3][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v25, v25, %0" :  : "f"(0.0f) : "v25", "memory");
asm volatile("vse32.v v25, (%0)" :  : "r"(&R[t9 + 4][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v26, v26, %0" :  : "f"(0.0f) : "v26", "memory");
asm volatile("vse32.v v26, (%0)" :  : "r"(&R[t9 + 5][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v27, v27, %0" :  : "f"(0.0f) : "v27", "memory");
asm volatile("vse32.v v27, (%0)" :  : "r"(&R[t9 + 6][t11 + 1][v_origin + 64]) : "memory");
}
v_origin=(0)+256;
asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region3_vl) : "r"((size_t)32) : "memory");
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin]) : "v5", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin]) : "v7", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t9 + 1][t11 + 1][v_origin]) : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t9 + 2][t11 + 1][v_origin]) : "v9", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t9 + 3][t11 + 1][v_origin]) : "v10", "memory");
asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t9 + 4][t11 + 1][v_origin]) : "v11", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t9 + 5][t11 + 1][v_origin]) : "v12", "memory");
asm volatile("vle32.v v13, (%0)" :  : "r"(&O[t9 + 6][t11 + 1][v_origin]) : "v13", "memory");
for(t13 = 0;t13 <= 63;t13++){
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v13", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin]) : "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin]) : "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin]) : "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t9 + 1][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t9 + 2][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t9 + 3][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t9 + 4][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t9 + 5][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&O[t9 + 6][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t9][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&R[t9 + 1][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&R[t9 + 2][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t9 + 3][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&R[t9 + 4][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&R[t9 + 5][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&R[t9 + 6][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&R[t9][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&R[t9 + 1][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&R[t9 + 2][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&R[t9 + 3][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&R[t9 + 4][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v12, v12, %0" :  : "f"(0.0f) : "v12", "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&R[t9 + 5][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v13, v13, %0" :  : "f"(0.0f) : "v13", "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&R[t9 + 6][t11 + 1][v_origin]) : "memory");
}
for(t11 = t11;t11 <= 63;t11++){
long v_origin;
size_t rv_region4_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region4_vl) : "r"((size_t)(64)) : "memory");
for(v_origin=0;v_origin<=(0)+128;v_origin+=128){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin]) : "v5", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t9][t11][v_origin + 64]) : "v7", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin + 64]) : "v8", "memory");
asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin + 64]) : "v9", "memory");
asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin + 64]) : "v10", "memory");
asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin + 64]) : "v11", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin + 64]) : "v12", "memory");
asm volatile("vle32.v v13, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin + 64]) : "v13", "memory");
for(t13 = 0;t13 <= 63;t13++){
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v0, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v1, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v2, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v3, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v4, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v5, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v6, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v0, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v1, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v2, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v3, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v4, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v5, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v6, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v0, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v1, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v2, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v3, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v4, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v5, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v6, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v0, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v1, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v2, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v3, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v4, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v5, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v6, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v1, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v3, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v15", "memory");
asm volatile("vfmacc.vf v5, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v14", "memory");
asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v7, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v8, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v9, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v10, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v11, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v12, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v13, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v7, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v8, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v9, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v10, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v11, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v12, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v13, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v7, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v8, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v9, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v10, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v11, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v12, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v13, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v13", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v13", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v7, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v7", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v8, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v8", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v9, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v9", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v10, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v10", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v11, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v11", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v12, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v12", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v13, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v13", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v7, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v7", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v8", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v9, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v9", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v10", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v11, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v11", "memory");
asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v14", "memory");
asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v12", "memory");
asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]) : "v15", "memory");
asm volatile("vfmacc.vf v13, %0, v15" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v13", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin]) : "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin]) : "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin]) : "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t9][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t9][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&R[t9 + 1][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&R[t9 + 2][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t9 + 3][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&R[t9 + 4][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&R[t9 + 5][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&R[t9 + 6][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vse32.v v7, (%0)" :  : "r"(&R[t9][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vse32.v v8, (%0)" :  : "r"(&R[t9 + 1][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vse32.v v9, (%0)" :  : "r"(&R[t9 + 2][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vse32.v v10, (%0)" :  : "r"(&R[t9 + 3][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vse32.v v11, (%0)" :  : "r"(&R[t9 + 4][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v12, v12, %0" :  : "f"(0.0f) : "v12", "memory");
asm volatile("vse32.v v12, (%0)" :  : "r"(&R[t9 + 5][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v13, v13, %0" :  : "f"(0.0f) : "v13", "memory");
asm volatile("vse32.v v13, (%0)" :  : "r"(&R[t9 + 6][t11][v_origin + 64]) : "memory");
}
v_origin=(0)+256;
asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region4_vl) : "r"((size_t)32) : "memory");
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin]) : "v3", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin]) : "v5", "memory");
asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin]) : "v6", "memory");
for(t13 = 0;t13 <= 63;t13++){
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v0, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v1, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v2, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v3, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v4, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v5, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v6, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v1, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v2, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v3, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v4, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v5, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v6, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v0, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v1, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v2, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v3, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v4, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v5, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v6, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v1, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v2, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v3, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v4, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v5, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v6, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v0, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v1, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v2, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v3, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v4, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v5, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v6, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v1, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v2, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v3, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v4, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v5, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v6, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v0, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v1, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v2, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v3, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v3", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v4, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v4", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v5, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v5", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v6, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v6", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v0", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v1, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v1", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v2, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v2", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v3, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v3", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v4, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v4", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v5, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v5", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v6, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v6", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v0, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v0", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 1][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v1, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v1", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 2][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v2, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v2", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 3][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v3, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v3", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 4][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v4, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v4", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t9 + 5][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v8", "memory");
asm volatile("vfmacc.vf v5, %0, v8" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v5", "memory");
asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t9 + 6][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]) : "v7", "memory");
asm volatile("vfmacc.vf v6, %0, v7" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v6", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t9 + 1][t11][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t9 + 2][t11][v_origin]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t9 + 3][t11][v_origin]) : "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t9 + 4][t11][v_origin]) : "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t9 + 5][t11][v_origin]) : "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t9 + 6][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t9][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&R[t9 + 1][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&R[t9 + 2][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t9 + 3][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vse32.v v4, (%0)" :  : "r"(&R[t9 + 4][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vse32.v v5, (%0)" :  : "r"(&R[t9 + 5][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vse32.v v6, (%0)" :  : "r"(&R[t9 + 6][t11][v_origin]) : "memory");
}
}
for(t9 = t9;t9 <= ((8 * t2) + 7);t9++){
{
for(t11 = 0;t11 <= (63 - 1);t11 += 2){
long v_origin;
size_t rv_region5_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region5_vl) : "r"((size_t)(64)) : "memory");
for(v_origin=0;v_origin<=(0)+128;v_origin+=128){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t9][t11][v_origin + 64]) : "v2", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin + 64]) : "v3", "memory");
for(t13 = 0;t13 <= 63;t13++){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v4", "memory");
asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v5", "memory");
asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v1", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]+rv_region5_vl-1)) : "v4", "memory");
asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]+rv_region5_vl-1)) : "v4", "memory");
asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v4", "memory");
asm volatile("vfmacc.vf v1, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v1", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]+rv_region5_vl-1)) : "v5", "memory");
asm volatile("vfmacc.vf v0, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]+rv_region5_vl-1)) : "v5", "memory");
asm volatile("vfmacc.vf v0, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v5", "memory");
asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v1", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]+rv_region5_vl-1)) : "v4", "memory");
asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]+rv_region5_vl-1)) : "v4", "memory");
asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v1", "memory");
asm volatile("vfmacc.vf v2, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v4", "memory");
asm volatile("vfmacc.vf v3, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v3", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]+rv_region5_vl-1)) : "v5", "memory");
asm volatile("vfmacc.vf v2, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v2", "memory");
asm volatile("vfmacc.vf v3, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v3", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]+rv_region5_vl-1)) : "v5", "memory");
asm volatile("vfmacc.vf v2, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v2", "memory");
asm volatile("vfmacc.vf v3, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v3", "memory");
asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v2", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v5", "memory");
asm volatile("vfmacc.vf v3, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v3", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]+rv_region5_vl-1)) : "v4", "memory");
asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v2", "memory");
asm volatile("vfmacc.vf v3, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v3", "memory");
asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]+rv_region5_vl-1)) : "v4", "memory");
asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v2", "memory");
asm volatile("vfmacc.vf v3, %0, v4" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v3", "memory");
asm volatile("vfmacc.vf v2, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v2", "memory");
asm volatile("vfmacc.vf v3, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v3", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]+rv_region5_vl-1)) : "v5", "memory");
asm volatile("vfmacc.vf v2, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v2", "memory");
asm volatile("vfmacc.vf v3, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v3", "memory");
asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]+rv_region5_vl-1)) : "v5", "memory");
asm volatile("vfmacc.vf v2, %0, v5" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v2", "memory");
asm volatile("vfmacc.vf v3, %0, v5" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v3", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin]) : "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t9][t11][v_origin + 64]) : "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t9][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&R[t9][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&R[t9][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&R[t9][t11 + 1][v_origin + 64]) : "memory");
}
v_origin=(0)+256;
asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region5_vl) : "r"((size_t)32) : "memory");
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin]) : "v1", "memory");
for(t13 = 0;t13 <= 63;t13++){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v3", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v1", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]+rv_region5_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]+rv_region5_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v2", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v1", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]+rv_region5_vl-1)) : "v3", "memory");
asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]+rv_region5_vl-1)) : "v3", "memory");
asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v1", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]+rv_region5_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]+rv_region5_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11 + 1][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v1", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t9][t11 + 1][v_origin]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t9][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&R[t9][t11 + 1][v_origin]) : "memory");
}
for(t11 = t11;t11 <= 63;t11++){
long v_origin;
size_t rv_region6_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region6_vl) : "r"((size_t)(64)) : "memory");
for(v_origin=0;v_origin<=(0)+128;v_origin+=128){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t9][t11][v_origin + 64]) : "v1", "memory");
for(t13 = 0;t13 <= 63;t13++){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v3", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]+rv_region6_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v0", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]+rv_region6_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]+rv_region6_vl-1)) : "v3", "memory");
asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v0", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]+rv_region6_vl-1)) : "v3", "memory");
asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + (v_origin + 64)]) : "v3", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]+rv_region6_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v0", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]+rv_region6_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + (v_origin + 64)]) : "v2", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + (v_origin + 64)]+rv_region6_vl-1)) : "v3", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + (v_origin + 64)]+rv_region6_vl-1)) : "v3", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v1", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v1", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + (v_origin + 64)]) : "v3", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + (v_origin + 64)]+rv_region6_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + (v_origin + 64)]+rv_region6_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v1", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v1", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + (v_origin + 64)]+rv_region6_vl-1)) : "v3", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v1", "memory");
asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + (v_origin + 64)]+rv_region6_vl-1)) : "v3", "memory");
asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v1", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t9][t11][v_origin + 64]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t9][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&R[t9][t11][v_origin + 64]) : "memory");
}
v_origin=(0)+256;
asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region6_vl) : "r"((size_t)32) : "memory");
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "v0", "memory");
for(t13 = 0;t13 <= 63;t13++){
asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 0)) + v_origin]) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 0)) + v_origin]) : "v2", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 1)) + v_origin]+rv_region6_vl-1)) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 1]) : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 0))) + (0 + 2)) + v_origin]+rv_region6_vl-1)) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 0)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 0]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 0)) + v_origin]) : "v1", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 1)) + v_origin]+rv_region6_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 1]) : "v0", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 1))) + (0 + 2)) + v_origin]+rv_region6_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 1)][0 + 2]) : "v0", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 0]) : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 1)) + v_origin]+rv_region6_vl-1)) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 1]) : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t9][t13][((((-36) * t13) + (18 * ((2 * t13) + 2))) + (0 + 2)) + v_origin]+rv_region6_vl-1)) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t11][t13][((-2) * t13) + ((2 * t13) + 2)][0 + 2]) : "v0", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t9][t11][v_origin]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t9][t11][v_origin]) : "memory");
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
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 15;t2++){
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl7; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl7) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "memory");
}
t5+=(int)rv_vl7*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl9; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl9) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
}
t5+=(int)rv_vl9*1;
}
}
{
for(t5 = 4 * t2;t5 <= (((4 * t2) + 3) - 3);t5 += 4){
long v_origin;
size_t rv_region11_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region11_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(bn_sum[t5 + 3]) : "v3", "memory");
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vle32.v v4, (%0)" :  : "r"(&R[t7][t5][(18 * t9) + v_origin]) : "v4", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&R[t7][t5 + 1][(18 * t9) + v_origin]) : "v5", "memory");
asm volatile("vfredosum.vs v0, v4, v0" :  :  : "v0", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&R[t7][t5 + 2][(18 * t9) + v_origin]) : "v4", "memory");
asm volatile("vfredosum.vs v1, v5, v1" :  :  : "v1", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&R[t7][t5 + 3][(18 * t9) + v_origin]) : "v5", "memory");
asm volatile("vfredosum.vs v2, v4, v2" :  :  : "v2", "memory");
asm volatile("vfredosum.vs v3, v5, v3" :  :  : "v3", "memory");
}
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(bn_sum[t5 + 3]) :  : "memory");
}
for(t5 = t5;t5 <= ((4 * t2) + 3);t5++){
long v_origin;
size_t rv_region12_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region12_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7][t5][(18 * t9) + v_origin]) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl13; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl13) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
}
t5+=(int)rv_vl13*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl17; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl17) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl17*1;
}
}
{
for(t5 = 4 * t2;t5 <= (((4 * t2) + 3) - 3);t5 += 4){
long v_origin;
size_t rv_region25_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region25_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sqsum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sqsum[t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(bn_sqsum[t5 + 3]) : "v3", "memory");
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vle32.v v4, (%0)" :  : "r"(&R[t7 - 31][t5][((18 * t9) + v_origin) - 285]) : "v4", "memory");
asm volatile("vfsub.vf v6, v4, %0" :  : "f"(bn_mean[t5]) : "v6", "memory");
asm volatile("vfmul.vv v6, v6, v6" :  :  : "v6", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&R[t7 - 31][t5 + 1][((18 * t9) + v_origin) - 285]) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfsub.vf v6, v5, %0" :  : "f"(bn_mean[t5 + 1]) : "v6", "memory");
asm volatile("vfmul.vv v6, v6, v6" :  :  : "v6", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&R[t7 - 31][t5 + 2][((18 * t9) + v_origin) - 285]) : "v4", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
asm volatile("vfsub.vf v6, v4, %0" :  : "f"(bn_mean[t5 + 2]) : "v6", "memory");
asm volatile("vfmul.vv v6, v6, v6" :  :  : "v6", "memory");
asm volatile("vle32.v v5, (%0)" :  : "r"(&R[t7 - 31][t5 + 3][((18 * t9) + v_origin) - 285]) : "v5", "memory");
asm volatile("vfredosum.vs v2, v6, v2" :  :  : "v2", "memory");
asm volatile("vfsub.vf v6, v5, %0" :  : "f"(bn_mean[t5 + 3]) : "v6", "memory");
asm volatile("vfmul.vv v6, v6, v6" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v3, v6, v3" :  :  : "v3", "memory");
}
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sqsum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sqsum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sqsum[t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(bn_sqsum[t5 + 3]) :  : "memory");
}
for(t5 = t5;t5 <= ((4 * t2) + 3);t5++){
long v_origin;
size_t rv_region26_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region26_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 31][t5][((18 * t9) + v_origin) - 285]) : "v1", "memory");
asm volatile("vfsub.vf v3, v1, %0" :  : "f"(bn_mean[t5]) : "v3", "memory");
asm volatile("vfmul.vv v3, v3, v3" :  :  : "v3", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
}
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sqsum[t5]) :  : "memory");
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl27; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl27) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
}
t5+=(int)rv_vl27*1;
}
}
for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl31; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl31) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t5][0]), "r"((ptrdiff_t)(1152)) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_invstd[0][t5]) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "memory");
}
t5+=(int)rv_vl31*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl37; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl37) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_gamma[t5]) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_beta[t5]) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "memory");
}
t5+=(int)rv_vl37*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl43; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl43) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl43*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl53; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl53) : "r"((size_t)((size_t)(((45)-t7)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][t7 - 30]) : "v1", "memory");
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
t7+=(int)rv_vl53*1;
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 37;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl63; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl63) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][((18 * t7) + t9) - 570]) : "v1", "memory");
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
t9+=(int)rv_vl63*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 38;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(37)){
size_t rv_vl73; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl73) : "r"((size_t)((size_t)(((37)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][((18 * t7) + t9) - 570]) : "v1", "memory");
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
t9+=(int)rv_vl73*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl83; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl83) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][((18 * t7) + t9) - 570]) : "v1", "memory");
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
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75]), "r"((ptrdiff_t)(8)) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75]), "r"((ptrdiff_t)(8)) : "v4", "memory");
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
asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[0][t5][t7 - 38][t9 - 38]) : "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&P[0][t5][t7 - 38][t9 - 38]) : "memory");
}
t9+=(int)rv_vl83*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 63;t7 <= 93;t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
for(t9 = 30;t9 <= 37;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl123; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl123) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][((18 * t9) + t11) - 570]) : "v1", "memory");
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
t11+=(int)rv_vl123*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl133; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl133) : "r"((size_t)((size_t)(((37)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][((18 * t9) + t11) - 570]) : "v1", "memory");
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
t11+=(int)rv_vl133*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl143; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl143) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][((18 * t9) + t11) - 570]) : "v1", "memory");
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
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75]), "r"((ptrdiff_t)(8)) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75]), "r"((ptrdiff_t)(8)) : "v4", "memory");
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
asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38]) : "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&P[t7 - 62][t5][t9 - 38][t11 - 38]) : "memory");
}
t11+=(int)rv_vl143*1;
}
}
}
}
}
}
}
}

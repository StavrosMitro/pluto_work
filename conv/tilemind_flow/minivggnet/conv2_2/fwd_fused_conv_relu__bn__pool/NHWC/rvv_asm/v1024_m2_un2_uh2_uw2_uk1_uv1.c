#include <math.h>
#include <stddef.h>
#include <stdint.h>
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
int t21;
int t22;
int t23;
int t24;
int t25;
int t26;
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 7;t2++){
for(t13 = 4 * t2;t13 <= ((4 * t2) + 3);t13++){
for(t15 = 0;t15 <= 15;t15++){
for(t17 = 0;t17 <= 15;t17++){
{
t19 = 0;
while(t19<=(63)){
size_t rv_vl1; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((size_t)(((63)-t19)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bias[t19]) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t13][t15][t17][t19]) : "memory");
}
t19+=(int)rv_vl1*1;
}
}
}
}
}
{
for(t13 = 4 * t2;t13 <= (((4 * t2) + 3) - 1);t13 += 2){
for(t15 = 0;t15 <= (15 - 1);t15 += 2){
for(t17 = 0;t17 <= (15 - 1);t17 += 2){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region3_vl; asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(rv_region3_vl) : "r"((size_t)(64)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13 + 1][t15][t17][t19]) : "v2", "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t13][t15 + 1][t17][t19]) : "v4", "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t13 + 1][t15 + 1][t17][t19]) : "v6", "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t13][t15][t17 + 1][t19]) : "v8", "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[t13 + 1][t15][t17 + 1][t19]) : "v10", "v11", "memory");
asm volatile("vfmv.s.f v12, %0" :  : "f"(O[t13][t15 + 1][t17 + 1][t19]) : "v12", "v13", "memory");
asm volatile("vfmv.s.f v14, %0" :  : "f"(O[t13 + 1][t15 + 1][t17 + 1][t19]) : "v14", "v15", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v0, v24, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v2, v24, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v4, v24, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v6, v24, v6" :  :  : "v6", "v7", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v8, v24, v8" :  :  : "v8", "v9", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v16", "v17", "memory");
asm volatile("vlse32.v v18, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v18", "v19", "memory");
asm volatile("vfredosum.vs v10, v24, v10" :  :  : "v10", "v11", "memory");
asm volatile("vfmul.vv v24, v16, v18" :  :  : "v24", "v25", "memory");
asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v20", "v21", "memory");
asm volatile("vlse32.v v22, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v22", "v23", "memory");
asm volatile("vfredosum.vs v12, v24, v12" :  :  : "v12", "v13", "memory");
asm volatile("vfmul.vv v24, v20, v22" :  :  : "v24", "v25", "memory");
asm volatile("vfredosum.vs v14, v24, v14" :  :  : "v14", "v15", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13 + 1][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t13 + 1][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[t13 + 1][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(O[t13][t15 + 1][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(O[t13 + 1][t15 + 1][t17 + 1][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m2, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "v1", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "v3", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13 + 1][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "v5", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "v7", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t13 + 1][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "v9", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "v11", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[t13 + 1][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v12, v12, %0" :  : "f"(0.0f) : "v12", "v13", "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(R[t13][t15 + 1][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v14, v14, %0" :  : "f"(0.0f) : "v14", "v15", "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(R[t13 + 1][t15 + 1][t17 + 1][t19]) :  : "memory");
}
}
for(t17 = t17;t17 <= 15;t17++){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region4_vl; asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(rv_region4_vl) : "r"((size_t)(64)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13 + 1][t15][t17][t19]) : "v2", "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t13][t15 + 1][t17][t19]) : "v4", "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t13 + 1][t15 + 1][t17][t19]) : "v6", "v7", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13 + 1][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t13 + 1][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m2, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "v1", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "v3", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13 + 1][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "v5", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "v7", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t13 + 1][t15 + 1][t17][t19]) :  : "memory");
}
}
}
for(t15 = t15;t15 <= 15;t15++){
for(t17 = 0;t17 <= (15 - 1);t17 += 2){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region5_vl; asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(rv_region5_vl) : "r"((size_t)(64)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13 + 1][t15][t17][t19]) : "v2", "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t13][t15][t17 + 1][t19]) : "v4", "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t13 + 1][t15][t17 + 1][t19]) : "v6", "v7", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13 + 1][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t13 + 1][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m2, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "v1", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "v3", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13 + 1][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "v5", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "v7", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t13 + 1][t15][t17 + 1][t19]) :  : "memory");
}
}
for(t17 = t17;t17 <= 15;t17++){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region6_vl; asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(rv_region6_vl) : "r"((size_t)(64)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13 + 1][t15][t17][t19]) : "v2", "v3", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13 + 1][t15][t17][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m2, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "v1", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "v3", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13 + 1][t15][t17][t19]) :  : "memory");
}
}
}
}
for(t13 = t13;t13 <= ((4 * t2) + 3);t13++){
{
for(t15 = 0;t15 <= (15 - 1);t15 += 2){
for(t17 = 0;t17 <= (15 - 1);t17 += 2){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region7_vl; asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(rv_region7_vl) : "r"((size_t)(64)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15 + 1][t17][t19]) : "v2", "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t13][t15][t17 + 1][t19]) : "v4", "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t13][t15 + 1][t17 + 1][t19]) : "v6", "v7", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "v3", "memory");
asm volatile("vfmul.vv v16, v8, v10" :  :  : "v16", "v17", "memory");
asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v12", "v13", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v14", "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "v5", "memory");
asm volatile("vfmul.vv v16, v12, v14" :  :  : "v16", "v17", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "v7", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t13][t15 + 1][t17 + 1][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m2, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "v1", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "v3", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "v5", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "v7", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t13][t15 + 1][t17 + 1][t19]) :  : "memory");
}
}
for(t17 = t17;t17 <= 15;t17++){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region8_vl; asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(rv_region8_vl) : "r"((size_t)(64)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15 + 1][t17][t19]) : "v2", "v3", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m2, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "v1", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "v3", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15 + 1][t17][t19]) :  : "memory");
}
}
}
for(t15 = t15;t15 <= 15;t15++){
{
for(t17 = 0;t17 <= (15 - 1);t17 += 2){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region9_vl; asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(rv_region9_vl) : "r"((size_t)(64)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15][t17 + 1][t19]) : "v2", "v3", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v4", "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v6", "v7", "memory");
asm volatile("vfmul.vv v12, v4, v6" :  :  : "v12", "v13", "memory");
asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v8", "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "v1", "memory");
asm volatile("vfmul.vv v12, v8, v10" :  :  : "v12", "v13", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "v3", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m2, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "v1", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "v3", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15][t17 + 1][t19]) :  : "memory");
}
}
for(t17 = t17;t17 <= 15;t17++){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region10_vl; asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(rv_region10_vl) : "r"((size_t)(64)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=64){
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]) : "v2", "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(256)) : "v4", "v5", "memory");
asm volatile("vfmul.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m2, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "v1", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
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
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 7;t2++){
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl11; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl11) : "r"((size_t)((size_t)((((8 * t2) + 7)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "memory");
}
t5+=(int)rv_vl11*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl13; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl13) : "r"((size_t)((size_t)((((8 * t2) + 7)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
}
t5+=(int)rv_vl13*1;
}
}
{
for(t5 = 8 * t2;t5 <= (((8 * t2) + 7) - 7);t5 += 8){
long v_origin;
size_t rv_region15_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region15_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(bn_sum[t5 + 3]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(bn_sum[t5 + 4]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(bn_sum[t5 + 5]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(bn_sum[t5 + 6]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(bn_sum[t5 + 7]) : "v7", "memory");
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5]), "r"((ptrdiff_t)(256)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 1]), "r"((ptrdiff_t)(256)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 2]), "r"((ptrdiff_t)(256)) : "v8", "memory");
asm volatile("vfredosum.vs v1, v9, v1" :  :  : "v1", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 3]), "r"((ptrdiff_t)(256)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 4]), "r"((ptrdiff_t)(256)) : "v8", "memory");
asm volatile("vfredosum.vs v3, v9, v3" :  :  : "v3", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 5]), "r"((ptrdiff_t)(256)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v8, v4" :  :  : "v4", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 6]), "r"((ptrdiff_t)(256)) : "v8", "memory");
asm volatile("vfredosum.vs v5, v9, v5" :  :  : "v5", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 7]), "r"((ptrdiff_t)(256)) : "v9", "memory");
asm volatile("vfredosum.vs v6, v8, v6" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v7, v9, v7" :  :  : "v7", "memory");
}
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(bn_sum[t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(bn_sum[t5 + 3]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(bn_sum[t5 + 4]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(bn_sum[t5 + 5]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(bn_sum[t5 + 6]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(bn_sum[t5 + 7]) :  : "memory");
}
for(t5 = t5;t5 <= ((8 * t2) + 7);t5++){
long v_origin;
size_t rv_region16_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region16_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl17; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl17) : "r"((size_t)((size_t)((((8 * t2) + 7)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
}
t5+=(int)rv_vl17*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl21; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl21) : "r"((size_t)((size_t)((((8 * t2) + 7)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl21*1;
}
}
{
for(t5 = 8 * t2;t5 <= (((8 * t2) + 7) - 7);t5 += 8){
long v_origin;
size_t rv_region29_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region29_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sqsum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sqsum[t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(bn_sqsum[t5 + 3]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(bn_sqsum[t5 + 4]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(bn_sqsum[t5 + 5]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(bn_sqsum[t5 + 6]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(bn_sqsum[t5 + 7]) : "v7", "memory");
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5]), "r"((ptrdiff_t)(256)) : "v8", "memory");
asm volatile("vfsub.vf v10, v8, %0" :  : "f"(bn_mean[t5]) : "v10", "memory");
asm volatile("vfmul.vv v10, v10, v10" :  :  : "v10", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 1]), "r"((ptrdiff_t)(256)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfsub.vf v10, v9, %0" :  : "f"(bn_mean[t5 + 1]) : "v10", "memory");
asm volatile("vfmul.vv v10, v10, v10" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 2]), "r"((ptrdiff_t)(256)) : "v8", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfsub.vf v10, v8, %0" :  : "f"(bn_mean[t5 + 2]) : "v10", "memory");
asm volatile("vfmul.vv v10, v10, v10" :  :  : "v10", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 3]), "r"((ptrdiff_t)(256)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfsub.vf v10, v9, %0" :  : "f"(bn_mean[t5 + 3]) : "v10", "memory");
asm volatile("vfmul.vv v10, v10, v10" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 4]), "r"((ptrdiff_t)(256)) : "v8", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfsub.vf v10, v8, %0" :  : "f"(bn_mean[t5 + 4]) : "v10", "memory");
asm volatile("vfmul.vv v10, v10, v10" :  :  : "v10", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 5]), "r"((ptrdiff_t)(256)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfsub.vf v10, v9, %0" :  : "f"(bn_mean[t5 + 5]) : "v10", "memory");
asm volatile("vfmul.vv v10, v10, v10" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 6]), "r"((ptrdiff_t)(256)) : "v8", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
asm volatile("vfsub.vf v10, v8, %0" :  : "f"(bn_mean[t5 + 6]) : "v10", "memory");
asm volatile("vfmul.vv v10, v10, v10" :  :  : "v10", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 7]), "r"((ptrdiff_t)(256)) : "v9", "memory");
asm volatile("vfredosum.vs v6, v10, v6" :  :  : "v6", "memory");
asm volatile("vfsub.vf v10, v9, %0" :  : "f"(bn_mean[t5 + 7]) : "v10", "memory");
asm volatile("vfmul.vv v10, v10, v10" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v7, v10, v7" :  :  : "v7", "memory");
}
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
}
for(t5 = t5;t5 <= ((8 * t2) + 7);t5++){
long v_origin;
size_t rv_region30_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region30_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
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
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl31; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl31) : "r"((size_t)((size_t)((((8 * t2) + 7)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
}
t5+=(int)rv_vl31*1;
}
}
for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl35; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl35) : "r"((size_t)((size_t)((((8 * t2) + 7)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][0][0][t5]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_invstd[0][t5]) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "memory");
}
t5+=(int)rv_vl35*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl41; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl41) : "r"((size_t)((size_t)((((8 * t2) + 7)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_gamma[t5]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_beta[t5]) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][0][0][t5]) : "memory");
}
t5+=(int)rv_vl41*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl47; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl47) : "r"((size_t)((size_t)((((8 * t2) + 7)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl47*1;
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl57; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl57) : "r"((size_t)((size_t)(((45)-t7)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][0][t7 - 30][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][0][t7 - 30][t5]), "r"((ptrdiff_t)(256)) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[0][0][t7 - 30][t5]), "r"((ptrdiff_t)(256)) : "memory");
}
t7+=(int)rv_vl57*1;
}
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 31;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl67; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl67) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 - 30][t9 - 30][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t7 - 30][t9 - 30][t5]), "r"((ptrdiff_t)(256)) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[0][t7 - 30][t9 - 30][t5]), "r"((ptrdiff_t)(256)) : "memory");
}
t9+=(int)rv_vl67*1;
}
}
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 63;t7 <= 93;t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
for(t9 = 30;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl77; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl77) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 - 62][t9 - 30][t11 - 30][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5]), "r"((ptrdiff_t)(256)) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t9 - 30][t11 - 30][t5]), "r"((ptrdiff_t)(256)) : "memory");
}
t11+=(int)rv_vl77*1;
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
size_t rv_vl87; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl87) : "r"((size_t)((size_t)(((63)-t15)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[t9][2 * t11][2 * t13][t15]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&Y[t9][(2 * t11) + 1][2 * t13][t15]) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[t9][2 * t11][(2 * t13) + 1][t15]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&Y[t9][(2 * t11) + 1][(2 * t13) + 1][t15]) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&P[t9][t11][t13][t15]) : "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[t9][2 * t11][2 * t13][t15]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&Y[t9][(2 * t11) + 1][2 * t13][t15]) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vle32.v v3, (%0)" :  : "r"(&Y[t9][2 * t11][(2 * t13) + 1][t15]) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vle32.v v4, (%0)" :  : "r"(&Y[t9][(2 * t11) + 1][(2 * t13) + 1][t15]) : "v4", "memory");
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
t15+=(int)rv_vl87*1;
}
}
}
}
}
}
}
}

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
for(t13 = 4 * t2;t13 <= ((4 * t2) + 3);t13++){
{
for(t15 = 0;t15 <= (15 - 2);t15 += 3){
for(t17 = 0;t17 <= (15 - 2);t17 += 3){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region3_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region3_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t13][t15 + 1][t17][t19]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15 + 2][t17][t19]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t13][t15][t17 + 1][t19]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t13][t15 + 1][t17 + 1][t19]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t13][t15 + 2][t17 + 1][t19]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t13][t15][t17 + 2][t19]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t13][t15 + 1][t17 + 2][t19]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t13][t15 + 2][t17 + 2][t19]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(O[t13][t15][t17][t19 + 1]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[t13][t15 + 1][t17][t19 + 1]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(O[t13][t15 + 2][t17][t19 + 1]) : "v11", "memory");
asm volatile("vfmv.s.f v12, %0" :  : "f"(O[t13][t15][t17 + 1][t19 + 1]) : "v12", "memory");
asm volatile("vfmv.s.f v13, %0" :  : "f"(O[t13][t15 + 1][t17 + 1][t19 + 1]) : "v13", "memory");
asm volatile("vfmv.s.f v14, %0" :  : "f"(O[t13][t15 + 2][t17 + 1][t19 + 1]) : "v14", "memory");
asm volatile("vfmv.s.f v15, %0" :  : "f"(O[t13][t15][t17 + 2][t19 + 1]) : "v15", "memory");
asm volatile("vfmv.s.f v16, %0" :  : "f"(O[t13][t15 + 1][t17 + 2][t19 + 1]) : "v16", "memory");
asm volatile("vfmv.s.f v17, %0" :  : "f"(O[t13][t15 + 2][t17 + 2][t19 + 1]) : "v17", "memory");
asm volatile("vfmv.s.f v18, %0" :  : "f"(O[t13][t15][t17][t19 + 2]) : "v18", "memory");
asm volatile("vfmv.s.f v19, %0" :  : "f"(O[t13][t15 + 1][t17][t19 + 2]) : "v19", "memory");
asm volatile("vfmv.s.f v20, %0" :  : "f"(O[t13][t15 + 2][t17][t19 + 2]) : "v20", "memory");
asm volatile("vfmv.s.f v21, %0" :  : "f"(O[t13][t15][t17 + 1][t19 + 2]) : "v21", "memory");
asm volatile("vfmv.s.f v22, %0" :  : "f"(O[t13][t15 + 1][t17 + 1][t19 + 2]) : "v22", "memory");
asm volatile("vfmv.s.f v23, %0" :  : "f"(O[t13][t15 + 2][t17 + 1][t19 + 2]) : "v23", "memory");
asm volatile("vfmv.s.f v24, %0" :  : "f"(O[t13][t15][t17 + 2][t19 + 2]) : "v24", "memory");
asm volatile("vfmv.s.f v25, %0" :  : "f"(O[t13][t15 + 1][t17 + 2][t19 + 2]) : "v25", "memory");
asm volatile("vfmv.s.f v26, %0" :  : "f"(O[t13][t15 + 2][t17 + 2][t19 + 2]) : "v26", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15 + 2][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t13][t15 + 1][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t13][t15 + 2][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t13][t15][t17 + 2][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t13][t15 + 1][t17 + 2][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t13][t15 + 2][t17 + 2][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(O[t13][t15][t17][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[t13][t15 + 1][t17][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(O[t13][t15 + 2][t17][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(O[t13][t15][t17 + 1][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(O[t13][t15 + 1][t17 + 1][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(O[t13][t15 + 2][t17 + 1][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(O[t13][t15][t17 + 2][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(O[t13][t15 + 1][t17 + 2][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(O[t13][t15 + 2][t17 + 2][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(O[t13][t15][t17][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(O[t13][t15 + 1][t17][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(O[t13][t15 + 2][t17][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(O[t13][t15][t17 + 1][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(O[t13][t15 + 1][t17 + 1][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(O[t13][t15 + 2][t17 + 1][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v24" : "=f"(O[t13][t15][t17 + 2][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v25" : "=f"(O[t13][t15 + 1][t17 + 2][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v26" : "=f"(O[t13][t15 + 2][t17 + 2][t19 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15 + 2][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t13][t15 + 1][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t13][t15 + 2][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t13][t15][t17 + 2][t19]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t13][t15 + 1][t17 + 2][t19]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t13][t15 + 2][t17 + 2][t19]) :  : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(R[t13][t15][t17][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[t13][t15 + 1][t17][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(R[t13][t15 + 2][t17][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v12, v12, %0" :  : "f"(0.0f) : "v12", "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(R[t13][t15][t17 + 1][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v13, v13, %0" :  : "f"(0.0f) : "v13", "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(R[t13][t15 + 1][t17 + 1][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v14, v14, %0" :  : "f"(0.0f) : "v14", "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(R[t13][t15 + 2][t17 + 1][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v15, v15, %0" :  : "f"(0.0f) : "v15", "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(R[t13][t15][t17 + 2][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v16, v16, %0" :  : "f"(0.0f) : "v16", "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(R[t13][t15 + 1][t17 + 2][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v17, v17, %0" :  : "f"(0.0f) : "v17", "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(R[t13][t15 + 2][t17 + 2][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v18, v18, %0" :  : "f"(0.0f) : "v18", "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(R[t13][t15][t17][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v19, v19, %0" :  : "f"(0.0f) : "v19", "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(R[t13][t15 + 1][t17][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v20, v20, %0" :  : "f"(0.0f) : "v20", "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(R[t13][t15 + 2][t17][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v21, v21, %0" :  : "f"(0.0f) : "v21", "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(R[t13][t15][t17 + 1][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v22, v22, %0" :  : "f"(0.0f) : "v22", "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(R[t13][t15 + 1][t17 + 1][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v23, v23, %0" :  : "f"(0.0f) : "v23", "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(R[t13][t15 + 2][t17 + 1][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v24, v24, %0" :  : "f"(0.0f) : "v24", "memory");
asm volatile("vfmv.f.s %0, v24" : "=f"(R[t13][t15][t17 + 2][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v25, v25, %0" :  : "f"(0.0f) : "v25", "memory");
asm volatile("vfmv.f.s %0, v25" : "=f"(R[t13][t15 + 1][t17 + 2][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v26, v26, %0" :  : "f"(0.0f) : "v26", "memory");
asm volatile("vfmv.f.s %0, v26" : "=f"(R[t13][t15 + 2][t17 + 2][t19 + 2]) :  : "memory");
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region4_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region4_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t13][t15 + 1][t17][t19]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15 + 2][t17][t19]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t13][t15][t17 + 1][t19]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t13][t15 + 1][t17 + 1][t19]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t13][t15 + 2][t17 + 1][t19]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t13][t15][t17 + 2][t19]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t13][t15 + 1][t17 + 2][t19]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t13][t15 + 2][t17 + 2][t19]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15 + 2][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t13][t15 + 1][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t13][t15 + 2][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t13][t15][t17 + 2][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t13][t15 + 1][t17 + 2][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t13][t15 + 2][t17 + 2][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15 + 2][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t13][t15 + 1][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t13][t15 + 2][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t13][t15][t17 + 2][t19]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t13][t15 + 1][t17 + 2][t19]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t13][t15 + 2][t17 + 2][t19]) :  : "memory");
}
}
for(t17 = t17;t17 <= 15;t17++){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region5_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region5_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t13][t15 + 1][t17][t19]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15 + 2][t17][t19]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t13][t15][t17][t19 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t13][t15 + 1][t17][t19 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t13][t15 + 2][t17][t19 + 1]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t13][t15][t17][t19 + 2]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t13][t15 + 1][t17][t19 + 2]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t13][t15 + 2][t17][t19 + 2]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15 + 2][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t13][t15][t17][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t13][t15 + 1][t17][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t13][t15 + 2][t17][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t13][t15][t17][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t13][t15 + 1][t17][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t13][t15 + 2][t17][t19 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15 + 2][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t13][t15][t17][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t13][t15 + 1][t17][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t13][t15 + 2][t17][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t13][t15][t17][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t13][t15 + 1][t17][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t13][t15 + 2][t17][t19 + 2]) :  : "memory");
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region6_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region6_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t13][t15 + 1][t17][t19]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15 + 2][t17][t19]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][(t15 + 2) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15 + 2][t17][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t13][t15 + 1][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15 + 2][t17][t19]) :  : "memory");
}
}
}
for(t15 = t15;t15 <= 15;t15++){
{
for(t17 = 0;t17 <= (15 - 2);t17 += 3){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region7_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region7_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t13][t15][t17 + 1][t19]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15][t17 + 2][t19]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t13][t15][t17][t19 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t13][t15][t17 + 1][t19 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t13][t15][t17 + 2][t19 + 1]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t13][t15][t17][t19 + 2]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t13][t15][t17 + 1][t19 + 2]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t13][t15][t17 + 2][t19 + 2]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15][t17 + 2][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t13][t15][t17][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t13][t15][t17 + 1][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t13][t15][t17 + 2][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t13][t15][t17][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t13][t15][t17 + 1][t19 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t13][t15][t17 + 2][t19 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15][t17 + 2][t19]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t13][t15][t17][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t13][t15][t17 + 1][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t13][t15][t17 + 2][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t13][t15][t17][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t13][t15][t17 + 1][t19 + 2]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t13][t15][t17 + 2][t19 + 2]) :  : "memory");
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region8_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region8_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t13][t15][t17 + 1][t19]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15][t17 + 2][t19]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][((t17 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][((t17 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][((t17 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15][t17 + 2][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t13][t15][t17 + 1][t19]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15][t17 + 2][t19]) :  : "memory");
}
}
for(t17 = t17;t17 <= 15;t17++){
{
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region9_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region9_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t13][t15][t17][t19 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t13][t15][t17][t19 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t13][t15][t17][t19 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t13][t15][t17][t19 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t13][t15][t17][t19]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t13][t15][t17][t19 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t13][t15][t17][t19 + 2]) :  : "memory");
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region10_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region10_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t13][t15][t17][t19]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t13][t15][t17][t19]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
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
size_t rv_vl11; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl11) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "memory");
}
t5+=(int)rv_vl11*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl13; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl13) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
}
t5+=(int)rv_vl13*1;
}
}
{
for(t5 = 4 * t2;t5 <= (((4 * t2) + 3) - 3);t5 += 4){
long v_origin;
size_t rv_region15_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region15_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sum[t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(bn_sum[t5 + 3]) : "v3", "memory");
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v4, v0" :  :  : "v0", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v5, v1" :  :  : "v1", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5 + 3]), "r"((ptrdiff_t)(0)) : "v5", "memory");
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
size_t rv_region16_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region16_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v1", "memory");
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
size_t rv_vl17; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl17) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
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
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl21; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl21) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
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
for(t5 = 4 * t2;t5 <= (((4 * t2) + 3) - 3);t5 += 4){
long v_origin;
size_t rv_region29_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region29_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sqsum[t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(bn_sqsum[t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(bn_sqsum[t5 + 3]) : "v3", "memory");
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfsub.vf v6, v4, %0" :  : "f"(bn_mean[t5]) : "v6", "memory");
asm volatile("vfmul.vv v6, v6, v6" :  :  : "v6", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfsub.vf v6, v5, %0" :  : "f"(bn_mean[t5 + 1]) : "v6", "memory");
asm volatile("vfmul.vv v6, v6, v6" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
asm volatile("vfsub.vf v6, v4, %0" :  : "f"(bn_mean[t5 + 2]) : "v6", "memory");
asm volatile("vfmul.vv v6, v6, v6" :  :  : "v6", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 3]), "r"((ptrdiff_t)(0)) : "v5", "memory");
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
size_t rv_region30_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region30_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5]), "r"((ptrdiff_t)(0)) : "v1", "memory");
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
size_t rv_vl31; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl31) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
}
t5+=(int)rv_vl31*1;
}
}
for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl35; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl35) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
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
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl41; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl41) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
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
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl47; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl47) : "r"((size_t)((size_t)((((4 * t2) + 3)-t5)/1+1))) : "memory");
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
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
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
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 37;t7++){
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
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 38;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(37)){
size_t rv_vl77; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl77) : "r"((size_t)((size_t)(((37)-t9)/1+1))) : "memory");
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
t9+=(int)rv_vl77*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl87; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl87) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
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
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5]), "r"((ptrdiff_t)(512)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5]), "r"((ptrdiff_t)(512)) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5]), "r"((ptrdiff_t)(512)) : "v4", "memory");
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
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&PoolIdx[0][t7 - 38][t9 - 38][t5]), "r"((ptrdiff_t)(256)) : "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5]), "r"((ptrdiff_t)(512)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5]), "r"((ptrdiff_t)(512)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vsse32.v v1, (%0), %1" :  : "r"(&P[0][t7 - 38][t9 - 38][t5]), "r"((ptrdiff_t)(256)) : "memory");
}
t9+=(int)rv_vl87*1;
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
size_t rv_vl127; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl127) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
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
t11+=(int)rv_vl127*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl137; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl137) : "r"((size_t)((size_t)(((37)-t11)/1+1))) : "memory");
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
t11+=(int)rv_vl137*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl147; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl147) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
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
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5]), "r"((ptrdiff_t)(512)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5]), "r"((ptrdiff_t)(512)) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5]), "r"((ptrdiff_t)(512)) : "v4", "memory");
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
asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5]), "r"((ptrdiff_t)(256)) : "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5]), "r"((ptrdiff_t)(512)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5]), "r"((ptrdiff_t)(512)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vsse32.v v1, (%0), %1" :  : "r"(&P[t7 - 62][t9 - 38][t11 - 38][t5]), "r"((ptrdiff_t)(256)) : "memory");
}
t11+=(int)rv_vl147*1;
}
}
}
}
}
}
}
}

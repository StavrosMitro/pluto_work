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
asm volatile("vle32.v v1, (%0)" :  : "r"(&bias[t5]) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[0][0][0][t5]) : "memory");
}
t5+=(int)rv_vl3*1;
}
}
for(t4 = 0;t4 <= 1;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = 2 * t4;t7 <= min(2, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region5_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region5_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][0][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][0][0][t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0][t7][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0][t7][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0][t7][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0][t7][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0][t7][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0][t7][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][0][0][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][0][0][t5 + 2]) :  : "memory");
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(2, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region6_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region6_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0][t7][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0][t7][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
}
}
}
}
for(t4 = 1;t4 <= 2;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region7_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region7_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][0][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][0][0][t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][1][t7 - 2][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[1][t7 - 2][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][1][t7 - 2][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[1][t7 - 2][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][1][t7 - 2][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[1][t7 - 2][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][0][0][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][0][0][t5 + 2]) :  : "memory");
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region8_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region8_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][1][t7 - 2][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[1][t7 - 2][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl9; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl9) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
}
t5+=(int)rv_vl9*1;
}
}
for(t4 = 2;t4 <= 3;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region11_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region11_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][0][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][0][0][t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][2][t7 - 4][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[2][t7 - 4][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][2][t7 - 4][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[2][t7 - 4][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][2][t7 - 4][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[2][t7 - 4][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][0][0][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][0][0][t5 + 2]) :  : "memory");
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region12_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region12_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][2][t7 - 4][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[2][t7 - 4][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl13; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl13) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][0][0][t5]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_sum[t5]) : "v2", "memory");
asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
}
t5+=(int)rv_vl13*1;
}
}
for(t4 = 0;t4 <= 7;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7][t5 + 1] = bias[t5 + 1];
O[0][0][t7][t5 + 2] = bias[t5 + 2];
O[0][0][t7 + 1][t5] = bias[t5];
O[0][0][t7 + 1][t5 + 1] = bias[t5 + 1];
O[0][0][t7 + 1][t5 + 2] = bias[t5 + 2];
O[0][0][t7 + 2][t5] = bias[t5];
O[0][0][t7 + 2][t5 + 1] = bias[t5 + 1];
O[0][0][t7 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region17_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region17_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][t7][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][t7][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][0][t7][t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][0][t7 + 1][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[0][0][t7 + 1][t5 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[0][0][t7 + 1][t5 + 2]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[0][0][t7 + 2][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[0][0][t7 + 2][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[0][0][t7 + 2][t5 + 2]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][t7][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][t7][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][0][t7][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][0][t7 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[0][0][t7 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[0][0][t7 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[0][0][t7 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[0][0][t7 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[0][0][t7 + 2][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][t7][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][t7][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][0][t7][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][0][t7 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[0][0][t7 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[0][0][t7 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[0][0][t7 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[0][0][t7 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[0][0][t7 + 2][t5 + 2]) :  : "memory");
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
bn_sum[t5 + 2] += R[0][0][t7][t5 + 2];
bn_sum[t5] += R[0][0][t7 + 1][t5];
bn_sum[t5 + 1] += R[0][0][t7 + 1][t5 + 1];
bn_sum[t5 + 2] += R[0][0][t7 + 1][t5 + 2];
bn_sum[t5] += R[0][0][t7 + 2][t5];
bn_sum[t5 + 1] += R[0][0][t7 + 2][t5 + 1];
bn_sum[t5 + 2] += R[0][0][t7 + 2][t5 + 2];
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7][t5 + 1] = bias[t5 + 1];
O[0][0][t7][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region18_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region18_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][t7][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][t7][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][0][t7][t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][t7][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][t7][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][0][t7][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][t7][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][t7][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][0][t7][t5 + 2]) :  : "memory");
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
bn_sum[t5 + 2] += R[0][0][t7][t5 + 2];
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7 + 1][t5] = bias[t5];
O[0][0][t7 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region19_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region19_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][t7][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][t7 + 1][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][0][t7 + 2][t5]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][t7][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][t7 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][0][t7 + 2][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][t7][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][t7 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][0][t7 + 2][t5]) :  : "memory");
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5] += R[0][0][t7 + 1][t5];
bn_sum[t5] += R[0][0][t7 + 2][t5];
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
{
long v_origin;
size_t rv_region20_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region20_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][t7][t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][t7][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][t7][t5]) :  : "memory");
}
bn_sum[t5] += R[0][0][t7][t5];
}
}
}
}
}
for(t4 = 0;t4 <= 7;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9][t5 + 2] = bias[t5 + 2];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9][t5 + 2] = bias[t5 + 2];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 1][t5 + 2] = bias[t5 + 2];
O[0][t7 + 1][t9 + 1][t5] = bias[t5];
O[0][t7 + 1][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9 + 1][t5 + 2] = bias[t5 + 2];
O[0][t7 + 2][t9 + 1][t5] = bias[t5];
O[0][t7 + 2][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9 + 1][t5 + 2] = bias[t5 + 2];
O[0][t7][t9 + 2][t5] = bias[t5];
O[0][t7][t9 + 2][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 2][t5 + 2] = bias[t5 + 2];
O[0][t7 + 1][t9 + 2][t5] = bias[t5];
O[0][t7 + 1][t9 + 2][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9 + 2][t5 + 2] = bias[t5 + 2];
O[0][t7 + 2][t9 + 2][t5] = bias[t5];
O[0][t7 + 2][t9 + 2][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region21_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region21_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7][t9][t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][t7 + 1][t9][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[0][t7 + 1][t9][t5 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[0][t7 + 1][t9][t5 + 2]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[0][t7 + 2][t9][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[0][t7 + 2][t9][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[0][t7 + 2][t9][t5 + 2]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(O[0][t7][t9 + 1][t5]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[0][t7][t9 + 1][t5 + 1]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(O[0][t7][t9 + 1][t5 + 2]) : "v11", "memory");
asm volatile("vfmv.s.f v12, %0" :  : "f"(O[0][t7 + 1][t9 + 1][t5]) : "v12", "memory");
asm volatile("vfmv.s.f v13, %0" :  : "f"(O[0][t7 + 1][t9 + 1][t5 + 1]) : "v13", "memory");
asm volatile("vfmv.s.f v14, %0" :  : "f"(O[0][t7 + 1][t9 + 1][t5 + 2]) : "v14", "memory");
asm volatile("vfmv.s.f v15, %0" :  : "f"(O[0][t7 + 2][t9 + 1][t5]) : "v15", "memory");
asm volatile("vfmv.s.f v16, %0" :  : "f"(O[0][t7 + 2][t9 + 1][t5 + 1]) : "v16", "memory");
asm volatile("vfmv.s.f v17, %0" :  : "f"(O[0][t7 + 2][t9 + 1][t5 + 2]) : "v17", "memory");
asm volatile("vfmv.s.f v18, %0" :  : "f"(O[0][t7][t9 + 2][t5]) : "v18", "memory");
asm volatile("vfmv.s.f v19, %0" :  : "f"(O[0][t7][t9 + 2][t5 + 1]) : "v19", "memory");
asm volatile("vfmv.s.f v20, %0" :  : "f"(O[0][t7][t9 + 2][t5 + 2]) : "v20", "memory");
asm volatile("vfmv.s.f v21, %0" :  : "f"(O[0][t7 + 1][t9 + 2][t5]) : "v21", "memory");
asm volatile("vfmv.s.f v22, %0" :  : "f"(O[0][t7 + 1][t9 + 2][t5 + 1]) : "v22", "memory");
asm volatile("vfmv.s.f v23, %0" :  : "f"(O[0][t7 + 1][t9 + 2][t5 + 2]) : "v23", "memory");
asm volatile("vfmv.s.f v24, %0" :  : "f"(O[0][t7 + 2][t9 + 2][t5]) : "v24", "memory");
asm volatile("vfmv.s.f v25, %0" :  : "f"(O[0][t7 + 2][t9 + 2][t5 + 1]) : "v25", "memory");
asm volatile("vfmv.s.f v26, %0" :  : "f"(O[0][t7 + 2][t9 + 2][t5 + 2]) : "v26", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7][t9][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[0][t7 + 1][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[0][t7 + 1][t9][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[0][t7 + 2][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[0][t7 + 2][t9][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(O[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[0][t7][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(O[0][t7][t9 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(O[0][t7 + 1][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(O[0][t7 + 1][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(O[0][t7 + 1][t9 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(O[0][t7 + 2][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(O[0][t7 + 2][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(O[0][t7 + 2][t9 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(O[0][t7][t9 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(O[0][t7][t9 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(O[0][t7][t9 + 2][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(O[0][t7 + 1][t9 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(O[0][t7 + 1][t9 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(O[0][t7 + 1][t9 + 2][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v24" : "=f"(O[0][t7 + 2][t9 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v25" : "=f"(O[0][t7 + 2][t9 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v26" : "=f"(O[0][t7 + 2][t9 + 2][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7][t9][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[0][t7 + 1][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[0][t7 + 1][t9][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[0][t7 + 2][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[0][t7 + 2][t9][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(R[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[0][t7][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(R[0][t7][t9 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v12, v12, %0" :  : "f"(0.0f) : "v12", "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(R[0][t7 + 1][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v13, v13, %0" :  : "f"(0.0f) : "v13", "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(R[0][t7 + 1][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v14, v14, %0" :  : "f"(0.0f) : "v14", "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(R[0][t7 + 1][t9 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v15, v15, %0" :  : "f"(0.0f) : "v15", "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(R[0][t7 + 2][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v16, v16, %0" :  : "f"(0.0f) : "v16", "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(R[0][t7 + 2][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v17, v17, %0" :  : "f"(0.0f) : "v17", "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(R[0][t7 + 2][t9 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v18, v18, %0" :  : "f"(0.0f) : "v18", "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(R[0][t7][t9 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v19, v19, %0" :  : "f"(0.0f) : "v19", "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(R[0][t7][t9 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v20, v20, %0" :  : "f"(0.0f) : "v20", "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(R[0][t7][t9 + 2][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v21, v21, %0" :  : "f"(0.0f) : "v21", "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(R[0][t7 + 1][t9 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v22, v22, %0" :  : "f"(0.0f) : "v22", "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(R[0][t7 + 1][t9 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v23, v23, %0" :  : "f"(0.0f) : "v23", "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(R[0][t7 + 1][t9 + 2][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v24, v24, %0" :  : "f"(0.0f) : "v24", "memory");
asm volatile("vfmv.f.s %0, v24" : "=f"(R[0][t7 + 2][t9 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v25, v25, %0" :  : "f"(0.0f) : "v25", "memory");
asm volatile("vfmv.f.s %0, v25" : "=f"(R[0][t7 + 2][t9 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v26, v26, %0" :  : "f"(0.0f) : "v26", "memory");
asm volatile("vfmv.f.s %0, v26" : "=f"(R[0][t7 + 2][t9 + 2][t5 + 2]) :  : "memory");
}
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9][t5 + 2] = bias[t5 + 2];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region22_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region22_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7][t9][t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][t7 + 1][t9][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[0][t7 + 1][t9][t5 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[0][t7 + 1][t9][t5 + 2]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[0][t7 + 2][t9][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[0][t7 + 2][t9][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[0][t7 + 2][t9][t5 + 2]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7][t9][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[0][t7 + 1][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[0][t7 + 1][t9][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[0][t7 + 2][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[0][t7 + 2][t9][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7][t9][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[0][t7 + 1][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[0][t7 + 1][t9][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[0][t7 + 2][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[0][t7 + 2][t9][t5 + 2]) :  : "memory");
}
}
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl23; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl23) : "r"((size_t)((size_t)(((15 - 2)-t9)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 1][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 1][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 2][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 2][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t9+=(int)rv_vl23*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl33; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl33) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5 + 2]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t9+=(int)rv_vl33*1;
}
}
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl37; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl37) : "r"((size_t)((size_t)(((15 - 2)-t9)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 1][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 1][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 2][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 2][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t9+=(int)rv_vl37*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl47; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl47) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5 + 2]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t9+=(int)rv_vl47*1;
}
}
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl51; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl51) : "r"((size_t)((size_t)(((15 - 2)-t9)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 1][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 1][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 2][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 2][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t9+=(int)rv_vl51*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl61; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl61) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5 + 2]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t9+=(int)rv_vl61*1;
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 1][t5 + 2] = bias[t5 + 2];
O[0][t7][t9 + 2][t5] = bias[t5];
O[0][t7][t9 + 2][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region65_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region65_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7][t9][t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][t7][t9 + 1][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[0][t7][t9 + 1][t5 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[0][t7][t9 + 1][t5 + 2]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[0][t7][t9 + 2][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[0][t7][t9 + 2][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[0][t7][t9 + 2][t5 + 2]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7][t9][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[0][t7][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[0][t7][t9 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[0][t7][t9 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[0][t7][t9 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[0][t7][t9 + 2][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7][t9][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[0][t7][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[0][t7][t9 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[0][t7][t9 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[0][t7][t9 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[0][t7][t9 + 2][t5 + 2]) :  : "memory");
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
bn_sum[t5 + 2] += R[0][t7][t9][t5 + 2];
bn_sum[t5] += R[0][t7][t9 + 1][t5];
bn_sum[t5 + 1] += R[0][t7][t9 + 1][t5 + 1];
bn_sum[t5 + 2] += R[0][t7][t9 + 1][t5 + 2];
bn_sum[t5] += R[0][t7][t9 + 2][t5];
bn_sum[t5 + 1] += R[0][t7][t9 + 2][t5 + 1];
bn_sum[t5 + 2] += R[0][t7][t9 + 2][t5 + 2];
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region66_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region66_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7][t9][t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7][t9][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7][t9][t5 + 2]) :  : "memory");
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
bn_sum[t5 + 2] += R[0][t7][t9][t5 + 2];
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7 + 1][t9 + 1][t5] = bias[t5];
O[0][t7 + 2][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 2][t5] = bias[t5];
O[0][t7 + 1][t9 + 2][t5] = bias[t5];
O[0][t7 + 2][t9 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region67_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region67_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7 + 1][t9][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7 + 2][t9][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][t7][t9 + 1][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[0][t7 + 1][t9 + 1][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[0][t7 + 2][t9 + 1][t5]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[0][t7][t9 + 2][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[0][t7 + 1][t9 + 2][t5]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[0][t7 + 2][t9 + 2][t5]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[0][t7 + 1][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[0][t7 + 2][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[0][t7][t9 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[0][t7 + 1][t9 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[0][t7 + 2][t9 + 2][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[0][t7 + 1][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[0][t7 + 2][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[0][t7][t9 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[0][t7 + 1][t9 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[0][t7 + 2][t9 + 2][t5]) :  : "memory");
}
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region68_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region68_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7 + 1][t9][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7 + 2][t9][t5]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7 + 2][t9][t5]) :  : "memory");
}
}
{
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl69; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl69) : "r"((size_t)((size_t)(((15 - 2)-t9)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl69*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl73; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl73) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl73*1;
}
}
}
{
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl75; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl75) : "r"((size_t)((size_t)(((15 - 2)-t9)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl75*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl79; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl79) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl79*1;
}
}
}
{
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl81; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl81) : "r"((size_t)((size_t)(((15 - 2)-t9)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl81*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl85; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl85) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl85*1;
}
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region87_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region87_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9 + 1][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7][t9 + 2][t5]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7][t9 + 2][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7][t9 + 2][t5]) :  : "memory");
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5] += R[0][t7][t9 + 1][t5];
bn_sum[t5] += R[0][t7][t9 + 2][t5];
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region88_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region88_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 2);t11 += 3){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11 + 1][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11 + 1][t5 + 2] = bias[t5 + 2];
O[t7][t9][t11 + 2][t5] = bias[t5];
O[t7][t9][t11 + 2][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 2][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 1][t11 + 2][t5] = bias[t5];
O[t7][t9 + 1][t11 + 2][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11 + 2][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 2][t11 + 2][t5] = bias[t5];
O[t7][t9 + 2][t11 + 2][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region89_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region89_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9][t11][t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 1][t11][t5 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9 + 1][t11][t5 + 2]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7][t9 + 2][t11][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t7][t9 + 2][t11][t5 + 2]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[t7][t9][t11 + 1][t5 + 1]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(O[t7][t9][t11 + 1][t5 + 2]) : "v11", "memory");
asm volatile("vfmv.s.f v12, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5]) : "v12", "memory");
asm volatile("vfmv.s.f v13, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5 + 1]) : "v13", "memory");
asm volatile("vfmv.s.f v14, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5 + 2]) : "v14", "memory");
asm volatile("vfmv.s.f v15, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5]) : "v15", "memory");
asm volatile("vfmv.s.f v16, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5 + 1]) : "v16", "memory");
asm volatile("vfmv.s.f v17, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5 + 2]) : "v17", "memory");
asm volatile("vfmv.s.f v18, %0" :  : "f"(O[t7][t9][t11 + 2][t5]) : "v18", "memory");
asm volatile("vfmv.s.f v19, %0" :  : "f"(O[t7][t9][t11 + 2][t5 + 1]) : "v19", "memory");
asm volatile("vfmv.s.f v20, %0" :  : "f"(O[t7][t9][t11 + 2][t5 + 2]) : "v20", "memory");
asm volatile("vfmv.s.f v21, %0" :  : "f"(O[t7][t9 + 1][t11 + 2][t5]) : "v21", "memory");
asm volatile("vfmv.s.f v22, %0" :  : "f"(O[t7][t9 + 1][t11 + 2][t5 + 1]) : "v22", "memory");
asm volatile("vfmv.s.f v23, %0" :  : "f"(O[t7][t9 + 1][t11 + 2][t5 + 2]) : "v23", "memory");
asm volatile("vfmv.s.f v24, %0" :  : "f"(O[t7][t9 + 2][t11 + 2][t5]) : "v24", "memory");
asm volatile("vfmv.s.f v25, %0" :  : "f"(O[t7][t9 + 2][t11 + 2][t5 + 1]) : "v25", "memory");
asm volatile("vfmv.s.f v26, %0" :  : "f"(O[t7][t9 + 2][t11 + 2][t5 + 2]) : "v26", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfmul.vv v31, v29, v30" :  :  : "v31", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vlse32.v v28, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v28", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfmul.vv v31, v27, v28" :  :  : "v31", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9][t11][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9 + 1][t11][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t7][t9 + 2][t11][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(O[t7][t9][t11 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(O[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(O[t7][t9 + 1][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(O[t7][t9 + 1][t11 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(O[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(O[t7][t9 + 2][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(O[t7][t9 + 2][t11 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(O[t7][t9][t11 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(O[t7][t9][t11 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(O[t7][t9][t11 + 2][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(O[t7][t9 + 1][t11 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(O[t7][t9 + 1][t11 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(O[t7][t9 + 1][t11 + 2][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v24" : "=f"(O[t7][t9 + 2][t11 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v25" : "=f"(O[t7][t9 + 2][t11 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v26" : "=f"(O[t7][t9 + 2][t11 + 2][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9][t11][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9 + 1][t11][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t7][t9 + 2][t11][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(R[t7][t9][t11 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v12, v12, %0" :  : "f"(0.0f) : "v12", "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(R[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v13, v13, %0" :  : "f"(0.0f) : "v13", "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(R[t7][t9 + 1][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v14, v14, %0" :  : "f"(0.0f) : "v14", "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(R[t7][t9 + 1][t11 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v15, v15, %0" :  : "f"(0.0f) : "v15", "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(R[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v16, v16, %0" :  : "f"(0.0f) : "v16", "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(R[t7][t9 + 2][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v17, v17, %0" :  : "f"(0.0f) : "v17", "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(R[t7][t9 + 2][t11 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v18, v18, %0" :  : "f"(0.0f) : "v18", "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(R[t7][t9][t11 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v19, v19, %0" :  : "f"(0.0f) : "v19", "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(R[t7][t9][t11 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v20, v20, %0" :  : "f"(0.0f) : "v20", "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(R[t7][t9][t11 + 2][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v21, v21, %0" :  : "f"(0.0f) : "v21", "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(R[t7][t9 + 1][t11 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v22, v22, %0" :  : "f"(0.0f) : "v22", "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(R[t7][t9 + 1][t11 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v23, v23, %0" :  : "f"(0.0f) : "v23", "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(R[t7][t9 + 1][t11 + 2][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v24, v24, %0" :  : "f"(0.0f) : "v24", "memory");
asm volatile("vfmv.f.s %0, v24" : "=f"(R[t7][t9 + 2][t11 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v25, v25, %0" :  : "f"(0.0f) : "v25", "memory");
asm volatile("vfmv.f.s %0, v25" : "=f"(R[t7][t9 + 2][t11 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v26, v26, %0" :  : "f"(0.0f) : "v26", "memory");
asm volatile("vfmv.f.s %0, v26" : "=f"(R[t7][t9 + 2][t11 + 2][t5 + 2]) :  : "memory");
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region90_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region90_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9][t11][t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 1][t11][t5 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9 + 1][t11][t5 + 2]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7][t9 + 2][t11][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t7][t9 + 2][t11][t5 + 2]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9][t11][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9 + 1][t11][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t7][t9 + 2][t11][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9][t11][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9 + 1][t11][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t7][t9 + 2][t11][t5 + 2]) :  : "memory");
}
}
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl91; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl91) : "r"((size_t)((size_t)(((15 - 2)-t11)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 2][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 2][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t11+=(int)rv_vl91*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl101; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl101) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 2]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t11+=(int)rv_vl101*1;
}
}
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl105; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl105) : "r"((size_t)((size_t)(((15 - 2)-t11)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 2][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 2][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t11+=(int)rv_vl105*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl115; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl115) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5 + 2]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t11+=(int)rv_vl115*1;
}
}
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl119; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl119) : "r"((size_t)((size_t)(((15 - 2)-t11)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 2][t5 + 1]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 2][t5 + 2]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t11+=(int)rv_vl119*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl129; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl129) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5 + 2]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 2]) :  : "v2", "memory");
}
t11+=(int)rv_vl129*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= (15 - 2);t11 += 3){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5 + 2] = bias[t5 + 2];
O[t7][t9][t11 + 2][t5] = bias[t5];
O[t7][t9][t11 + 2][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region133_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region133_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9][t11][t5 + 2]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9][t11 + 1][t5 + 1]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9][t11 + 1][t5 + 2]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7][t9][t11 + 2][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7][t9][t11 + 2][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t7][t9][t11 + 2][t5 + 2]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9][t11][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9][t11 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7][t9][t11 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7][t9][t11 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t7][t9][t11 + 2][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9][t11][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9][t11 + 1][t5 + 2]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7][t9][t11 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7][t9][t11 + 2][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t7][t9][t11 + 2][t5 + 2]) :  : "memory");
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
bn_sum[t5 + 2] += R[t7][t9][t11][t5 + 2];
bn_sum[t5] += R[t7][t9][t11 + 1][t5];
bn_sum[t5 + 1] += R[t7][t9][t11 + 1][t5 + 1];
bn_sum[t5 + 2] += R[t7][t9][t11 + 1][t5 + 2];
bn_sum[t5] += R[t7][t9][t11 + 2][t5];
bn_sum[t5 + 1] += R[t7][t9][t11 + 2][t5 + 1];
bn_sum[t5 + 2] += R[t7][t9][t11 + 2][t5 + 2];
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region134_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region134_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9][t11][t5 + 2]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9][t11][t5 + 2]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9][t11][t5 + 2]) :  : "memory");
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
bn_sum[t5 + 2] += R[t7][t9][t11][t5 + 2];
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 2);t11 += 3){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 2][t5] = bias[t5];
O[t7][t9 + 1][t11 + 2][t5] = bias[t5];
O[t7][t9 + 2][t11 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region135_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region135_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7][t9][t11 + 2][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7][t9 + 1][t11 + 2][t5]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t7][t9 + 2][t11 + 2][t5]) : "v8", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v0, v13, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v1, v13, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v2, v13, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v3, v13, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v4, v13, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v5, v13, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vfredosum.vs v6, v13, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v13, v11, v12" :  :  : "v13", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vfredosum.vs v7, v13, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v13, v9, v10" :  :  : "v13", "memory");
asm volatile("vfredosum.vs v8, v13, v8" :  :  : "v8", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7][t9][t11 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7][t9 + 1][t11 + 2][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t7][t9 + 2][t11 + 2][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7][t9][t11 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7][t9 + 1][t11 + 2][t5]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t7][t9 + 2][t11 + 2][t5]) :  : "memory");
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region136_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region136_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
}
}
{
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl137; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl137) : "r"((size_t)((size_t)(((15 - 2)-t11)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl137*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl141; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl141) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl141*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl143; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl143) : "r"((size_t)((size_t)(((15 - 2)-t11)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl143*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl147; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl147) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl147*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl149; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl149) : "r"((size_t)((size_t)(((15 - 2)-t11)/3+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 2][t5]), "r"((ptrdiff_t)(768)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl149*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl153; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl153) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl153*1;
}
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
for(t11 = 0;t11 <= (15 - 2);t11 += 3){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region155_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region155_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9][t11 + 2][t5]) : "v2", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vfredosum.vs v0, v7, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v7, v5, v6" :  :  : "v7", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vfredosum.vs v1, v7, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v7, v3, v4" :  :  : "v7", "memory");
asm volatile("vfredosum.vs v2, v7, v2" :  :  : "v2", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9][t11 + 2][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9][t11 + 2][t5]) :  : "memory");
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5] += R[t7][t9][t11 + 1][t5];
bn_sum[t5] += R[t7][t9][t11 + 2][t5];
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region156_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region156_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vfmul.vv v5, v1, v2" :  :  : "v5", "memory");
asm volatile("vfredosum.vs v0, v5, v0" :  :  : "v0", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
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
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl157; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl157) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
}
t5+=(int)rv_vl157*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl161; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl161) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl161*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region169_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region169_vl) : "r"((size_t)(16)) : "memory");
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
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 1]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v0, v31, v0" :  :  : "v0", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 1]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 2]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v1, v31, v1" :  :  : "v1", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 2]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 3]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v2, v31, v2" :  :  : "v2", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 3]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 4]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v3, v31, v3" :  :  : "v3", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 4]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 5]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v4, v31, v4" :  :  : "v4", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 5]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 6]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v5, v31, v5" :  :  : "v5", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 6]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 7]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v6, v31, v6" :  :  : "v6", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 7]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 8]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v7, v31, v7" :  :  : "v7", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 8]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 9]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v8, v31, v8" :  :  : "v8", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 9]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 10]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v9, v31, v9" :  :  : "v9", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 10]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 11]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v10, v31, v10" :  :  : "v10", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 11]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 12]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v11, v31, v11" :  :  : "v11", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 12]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 13]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v12, v31, v12" :  :  : "v12", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 13]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 14]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v13, v31, v13" :  :  : "v13", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 14]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 15]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v14, v31, v14" :  :  : "v14", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 15]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 16]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v15, v31, v15" :  :  : "v15", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 16]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 17]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v16, v31, v16" :  :  : "v16", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 17]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 18]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v17, v31, v17" :  :  : "v17", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 18]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 19]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v18, v31, v18" :  :  : "v18", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 19]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 20]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v19, v31, v19" :  :  : "v19", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 20]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 21]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v20, v31, v20" :  :  : "v20", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 21]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 22]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v21, v31, v21" :  :  : "v21", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 22]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 23]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v22, v31, v22" :  :  : "v22", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 23]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 24]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v23, v31, v23" :  :  : "v23", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 24]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 25]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v24, v31, v24" :  :  : "v24", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 25]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 26]), "r"((ptrdiff_t)(0)) : "v29", "memory");
asm volatile("vfredosum.vs v25, v31, v25" :  :  : "v25", "memory");
asm volatile("vfsub.vf v31, v29, %0" :  : "f"(bn_mean[t5 + 26]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v30, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 27]), "r"((ptrdiff_t)(0)) : "v30", "memory");
asm volatile("vfredosum.vs v26, v31, v26" :  :  : "v26", "memory");
asm volatile("vfsub.vf v31, v30, %0" :  : "f"(bn_mean[t5 + 27]) : "v31", "memory");
asm volatile("vfmul.vv v31, v31, v31" :  :  : "v31", "memory");
asm volatile("vlse32.v v29, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 28]), "r"((ptrdiff_t)(0)) : "v29", "memory");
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
size_t rv_region170_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region170_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 - 31][t9 - 15][v_origin - 15][t5]), "r"((ptrdiff_t)(0)) : "v1", "memory");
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
size_t rv_vl171; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl171) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
}
t5+=(int)rv_vl171*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl175; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl175) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][0][0][t5]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_invstd[0][t5]) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "memory");
}
t5+=(int)rv_vl175*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl181; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl181) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_gamma[t5]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_beta[t5]) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][0][0][t5]) : "memory");
}
t5+=(int)rv_vl181*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl187; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl187) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl187*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl197; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl197) : "r"((size_t)((size_t)((((2 * t4) + 1)-t7)/1+1))) : "memory");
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
t7+=(int)rv_vl197*1;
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
size_t rv_vl207; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl207) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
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
t9+=(int)rv_vl207*1;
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
size_t rv_vl217; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl217) : "r"((size_t)((size_t)(((37)-t9)/1+1))) : "memory");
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
t9+=(int)rv_vl217*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl227; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl227) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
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
t9+=(int)rv_vl227*1;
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
size_t rv_vl267; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl267) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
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
t11+=(int)rv_vl267*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl277; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl277) : "r"((size_t)((size_t)(((37)-t11)/1+1))) : "memory");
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
t11+=(int)rv_vl277*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl287; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl287) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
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
t11+=(int)rv_vl287*1;
}
}
}
}
}
}
}
}
}

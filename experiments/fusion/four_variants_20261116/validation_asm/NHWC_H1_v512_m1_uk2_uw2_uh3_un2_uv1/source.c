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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = 2 * t4;t7 <= min(2, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region5_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region5_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][0][t5 + 1]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0][t7][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0][t7][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0][t7][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0][t7][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][0][t5 + 1]) :  : "memory");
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region7_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region7_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][0][t5 + 1]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][1][t7 - 2][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[1][t7 - 2][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][1][t7 - 2][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[1][t7 - 2][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][0][t5 + 1]) :  : "memory");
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region11_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region11_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][0][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][0][t5 + 1]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][2][t7 - 4][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[2][t7 - 4][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][2][t7 - 4][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[2][t7 - 4][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][0][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][0][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][0][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][0][t5 + 1]) :  : "memory");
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7][t5 + 1] = bias[t5 + 1];
O[0][0][t7 + 1][t5] = bias[t5];
O[0][0][t7 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region17_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region17_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][t7][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][t7][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][0][t7 + 1][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][0][t7 + 1][t5 + 1]) : "v3", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][t7][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][t7][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][0][t7 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][0][t7 + 1][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][t7][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][t7][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][0][t7 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][0][t7 + 1][t5 + 1]) :  : "memory");
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
bn_sum[t5] += R[0][0][t7 + 1][t5];
bn_sum[t5 + 1] += R[0][0][t7 + 1][t5 + 1];
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region18_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region18_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][t7][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][t7][t5 + 1]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][t7][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][t7][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][t7][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][t7][t5 + 1]) :  : "memory");
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region19_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region19_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][0][t7][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][0][t7 + 1][t5]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][0][t7][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][0][t7 + 1][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][0][t7][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][0][t7 + 1][t5]) :  : "memory");
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5] += R[0][0][t7 + 1][t5];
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9 + 1][t5] = bias[t5];
O[0][t7 + 1][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9 + 1][t5] = bias[t5];
O[0][t7 + 2][t9 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region21_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region21_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7 + 1][t9][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][t7 + 1][t9][t5 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[0][t7 + 2][t9][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[0][t7 + 2][t9][t5 + 1]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[0][t7][t9 + 1][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[0][t7][t9 + 1][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[0][t7 + 1][t9 + 1][t5]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(O[0][t7 + 1][t9 + 1][t5 + 1]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[0][t7 + 2][t9 + 1][t5]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(O[0][t7 + 2][t9 + 1][t5 + 1]) : "v11", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][t7 + 1][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[0][t7 + 2][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[0][t7][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[0][t7 + 1][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(O[0][t7 + 1][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[0][t7 + 2][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(O[0][t7 + 2][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][t7 + 1][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[0][t7 + 2][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[0][t7][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[0][t7 + 1][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(R[0][t7 + 1][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[0][t7 + 2][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(R[0][t7 + 2][t9 + 1][t5 + 1]) :  : "memory");
}
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region22_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region22_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7 + 1][t9][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][t7 + 1][t9][t5 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[0][t7 + 2][t9][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[0][t7 + 2][t9][t5 + 1]) : "v5", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][t7 + 1][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[0][t7 + 2][t9][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][t7 + 1][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[0][t7 + 2][t9][t5 + 1]) :  : "memory");
}
}
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl23; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl23) : "r"((size_t)((size_t)(((15 - 1)-t9)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t9+=(int)rv_vl23*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl28; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl28) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t9+=(int)rv_vl28*1;
}
}
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl31; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl31) : "r"((size_t)((size_t)(((15 - 1)-t9)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t9+=(int)rv_vl31*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl36; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl36) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t9+=(int)rv_vl36*1;
}
}
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl39; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl39) : "r"((size_t)((size_t)(((15 - 1)-t9)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t9+=(int)rv_vl39*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl44; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl44) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t9+=(int)rv_vl44*1;
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region47_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region47_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7][t9 + 1][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][t7][t9 + 1][t5 + 1]) : "v3", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][t7][t9 + 1][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[0][t7][t9 + 1][t5 + 1]) :  : "memory");
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
bn_sum[t5] += R[0][t7][t9 + 1][t5];
bn_sum[t5 + 1] += R[0][t7][t9 + 1][t5 + 1];
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region48_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region48_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9][t5 + 1]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9][t5 + 1]) :  : "memory");
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7 + 1][t9 + 1][t5] = bias[t5];
O[0][t7 + 2][t9 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region49_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region49_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7 + 1][t9][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[0][t7 + 2][t9][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[0][t7][t9 + 1][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[0][t7 + 1][t9 + 1][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[0][t7 + 2][t9 + 1][t5]) : "v5", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7 + 1][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[0][t7 + 2][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[0][t7 + 1][t9 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[0][t7 + 2][t9 + 1][t5]) :  : "memory");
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
}
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region50_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region50_vl) : "r"((size_t)(16)) : "memory");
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
while(t9<=(15 - 1)){
size_t rv_vl51; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl51) : "r"((size_t)((size_t)(((15 - 1)-t9)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl51*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl54; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl54) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl54*1;
}
}
}
{
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl56; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl56) : "r"((size_t)((size_t)(((15 - 1)-t9)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl56*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl59; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl59) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 1][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl59*1;
}
}
}
{
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl61; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl61) : "r"((size_t)((size_t)(((15 - 1)-t9)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl61*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl64; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl64) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t7 + 2][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t9+=(int)rv_vl64*1;
}
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region66_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region66_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[0][t7][t9][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[0][t7][t9 + 1][t5]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[0][t7][t9 + 1][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[0][t7][t9][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[0][t7][t9 + 1][t5]) :  : "memory");
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5] += R[0][t7][t9 + 1][t5];
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region67_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region67_vl) : "r"((size_t)(16)) : "memory");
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region68_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region68_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7 + 1][t9][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7 + 1][t9][t11][t5 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9 + 1][t11][t5 + 1]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7 + 1][t9 + 1][t11][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7 + 1][t9 + 1][t11][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(O[t7][t9 + 2][t11][t5 + 1]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[t7 + 1][t9 + 2][t11][t5]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(O[t7 + 1][t9 + 2][t11][t5 + 1]) : "v11", "memory");
asm volatile("vfmv.s.f v12, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v12", "memory");
asm volatile("vfmv.s.f v13, %0" :  : "f"(O[t7][t9][t11 + 1][t5 + 1]) : "v13", "memory");
asm volatile("vfmv.s.f v14, %0" :  : "f"(O[t7 + 1][t9][t11 + 1][t5]) : "v14", "memory");
asm volatile("vfmv.s.f v15, %0" :  : "f"(O[t7 + 1][t9][t11 + 1][t5 + 1]) : "v15", "memory");
asm volatile("vfmv.s.f v16, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5]) : "v16", "memory");
asm volatile("vfmv.s.f v17, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5 + 1]) : "v17", "memory");
asm volatile("vfmv.s.f v18, %0" :  : "f"(O[t7 + 1][t9 + 1][t11 + 1][t5]) : "v18", "memory");
asm volatile("vfmv.s.f v19, %0" :  : "f"(O[t7 + 1][t9 + 1][t11 + 1][t5 + 1]) : "v19", "memory");
asm volatile("vfmv.s.f v20, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5]) : "v20", "memory");
asm volatile("vfmv.s.f v21, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5 + 1]) : "v21", "memory");
asm volatile("vfmv.s.f v22, %0" :  : "f"(O[t7 + 1][t9 + 2][t11 + 1][t5]) : "v22", "memory");
asm volatile("vfmv.s.f v23, %0" :  : "f"(O[t7 + 1][t9 + 2][t11 + 1][t5 + 1]) : "v23", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v0, v28, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v1, v28, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v2, v28, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v3, v28, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v4, v28, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v5, v28, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v6, v28, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v7, v28, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v8, v28, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v9, v28, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v10, v28, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v11, v28, v11" :  :  : "v11", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v12, v28, v12" :  :  : "v12", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v13, v28, v13" :  :  : "v13", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v14, v28, v14" :  :  : "v14", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v15, v28, v15" :  :  : "v15", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v16, v28, v16" :  :  : "v16", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v17, v28, v17" :  :  : "v17", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v18, v28, v18" :  :  : "v18", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v19, v28, v19" :  :  : "v19", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v20, v28, v20" :  :  : "v20", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vlse32.v v24, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v24", "memory");
asm volatile("vlse32.v v25, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v25", "memory");
asm volatile("vfredosum.vs v21, v28, v21" :  :  : "v21", "memory");
asm volatile("vfmul.vv v28, v24, v25" :  :  : "v28", "memory");
asm volatile("vlse32.v v26, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v26", "memory");
asm volatile("vlse32.v v27, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v27", "memory");
asm volatile("vfredosum.vs v22, v28, v22" :  :  : "v22", "memory");
asm volatile("vfmul.vv v28, v26, v27" :  :  : "v28", "memory");
asm volatile("vfredosum.vs v23, v28, v23" :  :  : "v23", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7 + 1][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7 + 1][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7 + 1][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(O[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[t7 + 1][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(O[t7 + 1][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(O[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(O[t7 + 1][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(O[t7 + 1][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(O[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(O[t7][t9 + 1][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(O[t7 + 1][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(O[t7 + 1][t9 + 1][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(O[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(O[t7][t9 + 2][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(O[t7 + 1][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(O[t7 + 1][t9 + 2][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7 + 1][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7 + 1][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7 + 1][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(R[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[t7 + 1][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(R[t7 + 1][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v12, v12, %0" :  : "f"(0.0f) : "v12", "memory");
asm volatile("vfmv.f.s %0, v12" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v13, v13, %0" :  : "f"(0.0f) : "v13", "memory");
asm volatile("vfmv.f.s %0, v13" : "=f"(R[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v14, v14, %0" :  : "f"(0.0f) : "v14", "memory");
asm volatile("vfmv.f.s %0, v14" : "=f"(R[t7 + 1][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v15, v15, %0" :  : "f"(0.0f) : "v15", "memory");
asm volatile("vfmv.f.s %0, v15" : "=f"(R[t7 + 1][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v16, v16, %0" :  : "f"(0.0f) : "v16", "memory");
asm volatile("vfmv.f.s %0, v16" : "=f"(R[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v17, v17, %0" :  : "f"(0.0f) : "v17", "memory");
asm volatile("vfmv.f.s %0, v17" : "=f"(R[t7][t9 + 1][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v18, v18, %0" :  : "f"(0.0f) : "v18", "memory");
asm volatile("vfmv.f.s %0, v18" : "=f"(R[t7 + 1][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v19, v19, %0" :  : "f"(0.0f) : "v19", "memory");
asm volatile("vfmv.f.s %0, v19" : "=f"(R[t7 + 1][t9 + 1][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v20, v20, %0" :  : "f"(0.0f) : "v20", "memory");
asm volatile("vfmv.f.s %0, v20" : "=f"(R[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v21, v21, %0" :  : "f"(0.0f) : "v21", "memory");
asm volatile("vfmv.f.s %0, v21" : "=f"(R[t7][t9 + 2][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v22, v22, %0" :  : "f"(0.0f) : "v22", "memory");
asm volatile("vfmv.f.s %0, v22" : "=f"(R[t7 + 1][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v23, v23, %0" :  : "f"(0.0f) : "v23", "memory");
asm volatile("vfmv.f.s %0, v23" : "=f"(R[t7 + 1][t9 + 2][t11 + 1][t5 + 1]) :  : "memory");
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region69_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region69_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7 + 1][t9][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7 + 1][t9][t11][t5 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9 + 1][t11][t5 + 1]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7 + 1][t9 + 1][t11][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7 + 1][t9 + 1][t11][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(O[t7][t9 + 2][t11][t5 + 1]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[t7 + 1][t9 + 2][t11][t5]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(O[t7 + 1][t9 + 2][t11][t5 + 1]) : "v11", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7 + 1][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7 + 1][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7 + 1][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(O[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[t7 + 1][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(O[t7 + 1][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7 + 1][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7 + 1][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7 + 1][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(R[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[t7 + 1][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(R[t7 + 1][t9 + 2][t11][t5 + 1]) :  : "memory");
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region70_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region70_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7 + 1][t9][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7 + 1][t9][t11][t5 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9][t11 + 1][t5 + 1]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7 + 1][t9][t11 + 1][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7 + 1][t9][t11 + 1][t5 + 1]) : "v7", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v0, v12, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v1, v12, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v2, v12, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v3, v12, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v4, v12, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v5, v12, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v12, v8, v9" :  :  : "v12", "memory");
asm volatile("vlse32.v v10, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v10", "memory");
asm volatile("vlse32.v v11, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v11", "memory");
asm volatile("vfredosum.vs v6, v12, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v12, v10, v11" :  :  : "v12", "memory");
asm volatile("vfredosum.vs v7, v12, v7" :  :  : "v7", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7 + 1][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7 + 1][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7 + 1][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7 + 1][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7 + 1][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7 + 1][t9][t11 + 1][t5 + 1]) :  : "memory");
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region71_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region71_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7 + 1][t9][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7 + 1][t9][t11][t5 + 1]) : "v3", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7 + 1][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7 + 1][t9][t11][t5 + 1]) :  : "memory");
}
}
}
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl72; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl72) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl72*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl77; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl77) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl77*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl80; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl80) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl80*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl85; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl85) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl85*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl88; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl88) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl88*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl93; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl93) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl93*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl96; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl96) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl96*2;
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
}
t11+=(int)rv_vl101*1;
}
}
}
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl104; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl104) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl104*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl109; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl109) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl109*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl112; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl112) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl112*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl117; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl117) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl117*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl120; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl120) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl120*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl125; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl125) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl125*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl128; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl128) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl128*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl133; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl133) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl133*1;
}
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region136_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region136_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7][t9 + 1][t11][t5 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9 + 2][t11][t5 + 1]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7][t9][t11 + 1][t5 + 1]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5 + 1]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5 + 1]) : "v11", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(O[t7][t9 + 1][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(O[t7][t9 + 2][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(R[t7][t9 + 1][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(R[t7][t9 + 2][t11 + 1][t5 + 1]) :  : "memory");
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region137_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region137_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7][t9 + 1][t11][t5 + 1]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9 + 2][t11][t5 + 1]) : "v5", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7][t9 + 1][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7][t9 + 2][t11][t5 + 1]) :  : "memory");
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl138; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl138) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl138*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl143; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl143) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl143*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl146; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl146) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl146*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl151; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl151) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl151*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl154; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl154) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5 + 1]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl154*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl159; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl159) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5 + 1]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5 + 1]) :  : "v2", "memory");
}
t11+=(int)rv_vl159*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region162_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region162_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7][t9][t11 + 1][t5 + 1]) : "v3", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7][t9][t11 + 1][t5 + 1]) :  : "memory");
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
bn_sum[t5] += R[t7][t9][t11 + 1][t5];
bn_sum[t5 + 1] += R[t7][t9][t11 + 1][t5 + 1];
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region163_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region163_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11][t5 + 1]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11][t5 + 1]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11][t5 + 1]) :  : "memory");
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region164_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region164_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7 + 1][t9][t11][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7 + 1][t9 + 1][t11][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7 + 1][t9 + 2][t11][t5]) : "v5", "memory");
asm volatile("vfmv.s.f v6, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v6", "memory");
asm volatile("vfmv.s.f v7, %0" :  : "f"(O[t7 + 1][t9][t11 + 1][t5]) : "v7", "memory");
asm volatile("vfmv.s.f v8, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5]) : "v8", "memory");
asm volatile("vfmv.s.f v9, %0" :  : "f"(O[t7 + 1][t9 + 1][t11 + 1][t5]) : "v9", "memory");
asm volatile("vfmv.s.f v10, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5]) : "v10", "memory");
asm volatile("vfmv.s.f v11, %0" :  : "f"(O[t7 + 1][t9 + 2][t11 + 1][t5]) : "v11", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v0, v16, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v1, v16, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v2, v16, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v3, v16, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v4, v16, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v5, v16, v5" :  :  : "v5", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v6, v16, v6" :  :  : "v6", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v7, v16, v7" :  :  : "v7", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v8, v16, v8" :  :  : "v8", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vlse32.v v12, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v12", "memory");
asm volatile("vlse32.v v13, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v13", "memory");
asm volatile("vfredosum.vs v9, v16, v9" :  :  : "v9", "memory");
asm volatile("vfmul.vv v16, v12, v13" :  :  : "v16", "memory");
asm volatile("vlse32.v v14, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v14", "memory");
asm volatile("vlse32.v v15, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v15", "memory");
asm volatile("vfredosum.vs v10, v16, v10" :  :  : "v10", "memory");
asm volatile("vfmul.vv v16, v14, v15" :  :  : "v16", "memory");
asm volatile("vfredosum.vs v11, v16, v11" :  :  : "v11", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7 + 1][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7 + 1][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(O[t7 + 1][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(O[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(O[t7 + 1][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(O[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(O[t7 + 1][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7 + 1][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7 + 1][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v6, v6, %0" :  : "f"(0.0f) : "v6", "memory");
asm volatile("vfmv.f.s %0, v6" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v7, v7, %0" :  : "f"(0.0f) : "v7", "memory");
asm volatile("vfmv.f.s %0, v7" : "=f"(R[t7 + 1][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v8, v8, %0" :  : "f"(0.0f) : "v8", "memory");
asm volatile("vfmv.f.s %0, v8" : "=f"(R[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v9, v9, %0" :  : "f"(0.0f) : "v9", "memory");
asm volatile("vfmv.f.s %0, v9" : "=f"(R[t7 + 1][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v10, v10, %0" :  : "f"(0.0f) : "v10", "memory");
asm volatile("vfmv.f.s %0, v10" : "=f"(R[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v11, v11, %0" :  : "f"(0.0f) : "v11", "memory");
asm volatile("vfmv.f.s %0, v11" : "=f"(R[t7 + 1][t9 + 2][t11 + 1][t5]) :  : "memory");
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region165_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region165_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7 + 1][t9][t11][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7 + 1][t9 + 1][t11][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7 + 1][t9 + 2][t11][t5]) : "v5", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7 + 1][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7 + 1][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7 + 1][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v4, v4, %0" :  : "f"(0.0f) : "v4", "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(R[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v5, v5, %0" :  : "f"(0.0f) : "v5", "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(R[t7 + 1][t9 + 2][t11][t5]) :  : "memory");
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9][t11 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region166_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region166_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7 + 1][t9][t11][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7 + 1][t9][t11 + 1][t5]) : "v3", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v0, v8, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v1, v8, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v8, v4, v5" :  :  : "v8", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v2, v8, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v8, v6, v7" :  :  : "v8", "memory");
asm volatile("vfredosum.vs v3, v8, v3" :  :  : "v3", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7 + 1][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v2, v2, %0" :  : "f"(0.0f) : "v2", "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmax.vf v3, v3, %0" :  : "f"(0.0f) : "v3", "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(R[t7 + 1][t9][t11 + 1][t5]) :  : "memory");
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region167_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region167_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7 + 1][t9][t11][t5]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7 + 1][t9][t11][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7 + 1][t9][t11][t5]) :  : "memory");
}
}
}
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl168; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl168) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl168*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl171; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl171) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl171*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl173; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl173) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl173*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl176; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl176) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl176*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl178; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl178) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl178*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl181; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl181) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl181*1;
}
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl183; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl183) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl183*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl186; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl186) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl186*1;
}
}
}
}
}
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl188; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl188) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl188*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl191; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl191) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl191*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl193; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl193) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl193*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl196; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl196) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 1][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl196*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl198; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl198) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl198*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl201; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl201) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9 + 2][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl201*1;
}
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl203; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl203) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl203*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl206; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl206) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7 + 1][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl206*1;
}
}
}
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region208_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region208_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9 + 1][t11][t5]) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0" :  : "f"(O[t7][t9 + 2][t11][t5]) : "v2", "memory");
asm volatile("vfmv.s.f v3, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v3", "memory");
asm volatile("vfmv.s.f v4, %0" :  : "f"(O[t7][t9 + 1][t11 + 1][t5]) : "v4", "memory");
asm volatile("vfmv.s.f v5, %0" :  : "f"(O[t7][t9 + 2][t11 + 1][t5]) : "v5", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v0, v10, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v1, v10, v1" :  :  : "v1", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v2, v10, v2" :  :  : "v2", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vlse32.v v6, (%0), %1" :  : "r"(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v6", "memory");
asm volatile("vlse32.v v7, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v7", "memory");
asm volatile("vfredosum.vs v3, v10, v3" :  :  : "v3", "memory");
asm volatile("vfmul.vv v10, v6, v7" :  :  : "v10", "memory");
asm volatile("vlse32.v v8, (%0), %1" :  : "r"(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v8", "memory");
asm volatile("vlse32.v v9, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v9", "memory");
asm volatile("vfredosum.vs v4, v10, v4" :  :  : "v4", "memory");
asm volatile("vfmul.vv v10, v8, v9" :  :  : "v10", "memory");
asm volatile("vfredosum.vs v5, v10, v5" :  :  : "v5", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9 + 1][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v2" : "=f"(O[t7][t9 + 2][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v3" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v4" : "=f"(O[t7][t9 + 1][t11 + 1][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v5" : "=f"(O[t7][t9 + 2][t11 + 1][t5]) :  : "memory");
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
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region209_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region209_vl) : "r"((size_t)(16)) : "memory");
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
while(t11<=(15 - 1)){
size_t rv_vl210; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl210) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl210*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl213; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl213) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl213*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl215; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl215) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl215*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl218; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl218) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 1][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl218*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl220; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl220) : "r"((size_t)((size_t)(((15 - 1)-t11)/2+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11 + 1][t5]), "r"((ptrdiff_t)(512)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl220*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl223; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl223) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[t7][t9 + 2][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
asm volatile("vfmv.s.f v2, %0\n\tvfredosum.vs v2, v1, v2\n\tvfmv.f.s %0, v2" : "+f"(bn_sum[t5]) :  : "v2", "memory");
}
t11+=(int)rv_vl223*1;
}
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region225_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region225_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(O[t7][t9][t11][t5]) : "v0", "memory");
asm volatile("vfmv.s.f v1, %0" :  : "f"(O[t7][t9][t11 + 1][t5]) : "v1", "memory");
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v2", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v3", "memory");
asm volatile("vfmul.vv v6, v2, v3" :  :  : "v6", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin]), "r"((ptrdiff_t)(0)) : "v4", "memory");
asm volatile("vlse32.v v5, (%0), %1" :  : "r"(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5]), "r"((ptrdiff_t)(0)) : "v5", "memory");
asm volatile("vfredosum.vs v0, v6, v0" :  :  : "v0", "memory");
asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
asm volatile("vfredosum.vs v1, v6, v1" :  :  : "v1", "memory");
}
asm volatile("vfmv.f.s %0, v0" : "=f"(O[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(O[t7][t9][t11 + 1][t5]) :  : "memory");
asm volatile("vsetivli zero, 1, e32, m1, ta, ma" :  :  : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vfmv.f.s %0, v0" : "=f"(R[t7][t9][t11][t5]) :  : "memory");
asm volatile("vfmax.vf v1, v1, %0" :  : "f"(0.0f) : "v1", "memory");
asm volatile("vfmv.f.s %0, v1" : "=f"(R[t7][t9][t11 + 1][t5]) :  : "memory");
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5] += R[t7][t9][t11 + 1][t5];
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region226_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region226_vl) : "r"((size_t)(16)) : "memory");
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
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl227; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl227) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
}
t5+=(int)rv_vl227*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl231; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl231) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl231*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region239_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region239_vl) : "r"((size_t)(16)) : "memory");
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
size_t rv_region240_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region240_vl) : "r"((size_t)(16)) : "memory");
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
size_t rv_vl241; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl241) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
}
t5+=(int)rv_vl241*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl245; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl245) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][0][0][t5]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_invstd[0][t5]) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "memory");
}
t5+=(int)rv_vl245*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl251; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl251) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_gamma[t5]) : "v1", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_beta[t5]) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][0][0][t5]) : "memory");
}
t5+=(int)rv_vl251*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl257; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl257) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl257*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl267; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl267) : "r"((size_t)((size_t)((((2 * t4) + 1)-t7)/1+1))) : "memory");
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
t7+=(int)rv_vl267*1;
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
size_t rv_vl277; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl277) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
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
t9+=(int)rv_vl277*1;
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
size_t rv_vl287; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl287) : "r"((size_t)((size_t)(((37)-t9)/1+1))) : "memory");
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
t9+=(int)rv_vl287*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl297; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl297) : "r"((size_t)((size_t)(((45)-t9)/1+1))) : "memory");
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
t9+=(int)rv_vl297*1;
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
size_t rv_vl337; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl337) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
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
t11+=(int)rv_vl337*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl347; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl347) : "r"((size_t)((size_t)(((37)-t11)/1+1))) : "memory");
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
t11+=(int)rv_vl347*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl357; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl357) : "r"((size_t)((size_t)(((45)-t11)/1+1))) : "memory");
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
t11+=(int)rv_vl357*1;
}
}
}
}
}
}
}
}
}

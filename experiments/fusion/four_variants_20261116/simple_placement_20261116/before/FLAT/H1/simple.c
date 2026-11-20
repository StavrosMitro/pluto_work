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
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl5; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl5) : "r"((size_t)((size_t)(((287)-t9)/1+1))) : "memory");
{
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bias[t5])) : "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t7][t5][t9]) : "memory");
}
t9+=(int)rv_vl5*1;
}
}
{
long v_origin;
size_t rv_region7_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region7_vl) : "r"((size_t)(16)) : "memory");
for(v_origin=0;v_origin<=(0)+272;v_origin+=16){
asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "v0", "memory");
for(t9 = 0;t9 <= 63;t9++){
asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin]) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]) : "v0", "memory");
asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin]) : "v2", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region7_vl-1)) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]) : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region7_vl-1)) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]) : "v0", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]) : "v0", "memory");
asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin]) : "v1", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region7_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]) : "v0", "memory");
asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region7_vl-1)) : "v2", "memory");
asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]) : "v0", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]) : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region7_vl-1)) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]) : "v0", "memory");
asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region7_vl-1)) : "v1", "memory");
asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]) : "v0", "memory");
}
asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t7][t5][v_origin]) : "memory");
}
}
{
long v_origin;
size_t rv_region8_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region8_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7][t5][(3 * t9) + v_origin]) : "v1", "memory");
asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl9; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl9) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
}
t5+=(int)rv_vl9*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl13; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl13) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl13*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region21_vl; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_region21_vl) : "r"((size_t)(16)) : "memory");
asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 31][t5][(3 * t9) + v_origin]) : "v1", "memory");
asm volatile("vfsub.vf v3, v1, %0" :  : "f"(bn_mean[t5]) : "v3", "memory");
asm volatile("vfmul.vv v3, v3, v3" :  :  : "v3", "memory");
asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
}
}
asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sqsum[t5]) :  : "memory");
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl22; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl22) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
}
t5+=(int)rv_vl22*1;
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
size_t rv_vl26; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl26) : "r"((size_t)((size_t)((((2 * t4) + 1)-t7)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][t7]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][0][t7]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][0][t7]) : "memory");
}
t7+=(int)rv_vl26*1;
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
size_t rv_vl36; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl36) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][((18 * 2) * t4) + t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][2 * t4][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][2 * t4][t9]) : "memory");
}
t9+=(int)rv_vl36*1;
}
}
Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl46; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl46) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][(18 * ((2 * t4) + 1)) + t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][(2 * t4) + 1][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9]) : "memory");
}
{
int rv_saved59=t9;int rv_end57=t9+(int)rv_vl46-1;
for(int rv_odd56=t9+((t9%2)==0);rv_odd56<=rv_end57;){
size_t rv_vl58; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl58) : "r"((size_t)((size_t)((rv_end57-rv_odd56)/2+1))) : "memory");t9=rv_odd56;
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[0][t5][((2 * t4) + 1) - 1][t9]), "r"((ptrdiff_t)(8)) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9]), "r"((ptrdiff_t)(8)) : "v4", "memory");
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
asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2]) : "memory");
}
rv_odd56+=2*(int)rv_vl58;}
t9=rv_saved59;
}
{
int rv_saved83=t9;int rv_end81=t9+(int)rv_vl46-1;
for(int rv_odd80=t9+((t9%2)==0);rv_odd80<=rv_end81;){
size_t rv_vl82; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl82) : "r"((size_t)((size_t)((rv_end81-rv_odd80)/2+1))) : "memory");t9=rv_odd80;
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][((2 * t4) + 1) - 1][t9]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2]) : "memory");
}
rv_odd80+=2*(int)rv_vl82;}
t9=rv_saved83;
}
t9+=(int)rv_vl46*1;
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
size_t rv_vl94; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl94) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][(18 * 1) + t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][1][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][1][t9]) : "memory");
}
{
int rv_saved107=t9;int rv_end105=t9+(int)rv_vl94-1;
for(int rv_odd104=t9+((t9%2)==0);rv_odd104<=rv_end105;){
size_t rv_vl106; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl106) : "r"((size_t)((size_t)((rv_end105-rv_odd104)/2+1))) : "memory");t9=rv_odd104;
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][1 - 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[0][t5][1 - 1][t9]), "r"((ptrdiff_t)(8)) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[0][t5][1][t9]), "r"((ptrdiff_t)(8)) : "v4", "memory");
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
asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2]) : "memory");
}
rv_odd104+=2*(int)rv_vl106;}
t9=rv_saved107;
}
{
int rv_saved131=t9;int rv_end129=t9+(int)rv_vl94-1;
for(int rv_odd128=t9+((t9%2)==0);rv_odd128<=rv_end129;){
size_t rv_vl130; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl130) : "r"((size_t)((size_t)((rv_end129-rv_odd128)/2+1))) : "memory");t9=rv_odd128;
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][1 - 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][1 - 1][t9]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][1][t9]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2]) : "memory");
}
rv_odd128+=2*(int)rv_vl130;}
t9=rv_saved131;
}
t9+=(int)rv_vl94*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl142; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl142) : "r"((size_t)((size_t)((((32 * t2) + 31)-t5)/1+1))) : "memory");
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
t5+=(int)rv_vl142*1;
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
{
t9 = 0;
while(t9<=(15)){
size_t rv_vl152; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl152) : "r"((size_t)((size_t)(((15)-t9)/1+1))) : "memory");
{
asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][t9]) : "v1", "memory");
asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[t7 - 62][t5][0][t9]) : "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[t7 - 62][t5][0][t9]) : "memory");
}
t9+=(int)rv_vl152*1;
}
}
for(t9 = 1;t9 <= 15;t9++){
Xnorm[t7 - 62][t5][t9][0] = (R[t7 - 62][t5][18 * t9] - bn_mean[t5]) * bn_invstd[t7 - 62][t5];
Y[t7 - 62][t5][t9][0] = (bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][0]) + bn_beta[t5];
{
t11 = 1;
while(t11<=(15)){
size_t rv_vl162; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl162) : "r"((size_t)((size_t)(((15)-t11)/1+1))) : "memory");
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
if(((t9 + 1) % 2) == 0){
{
int rv_saved175=t11;int rv_end173=t11+(int)rv_vl162-1;
for(int rv_odd172=t11+((t11%2)==0);rv_odd172<=rv_end173;){
size_t rv_vl174; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl174) : "r"((size_t)((size_t)((rv_end173-rv_odd172)/2+1))) : "memory");t11=rv_odd172;
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9 - 1][t11 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9][t11 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9 - 1][t11]), "r"((ptrdiff_t)(8)) : "v3", "memory");
asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9][t11]), "r"((ptrdiff_t)(8)) : "v4", "memory");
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
asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2]) : "memory");
}
rv_odd172+=2*(int)rv_vl174;}
t11=rv_saved175;
}
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved199=t11;int rv_end197=t11+(int)rv_vl162-1;
for(int rv_odd196=t11+((t11%2)==0);rv_odd196<=rv_end197;){
size_t rv_vl198; asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl198) : "r"((size_t)((size_t)((rv_end197-rv_odd196)/2+1))) : "memory");t11=rv_odd196;
{
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9 - 1][t11 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9][t11 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9 - 1][t11]), "r"((ptrdiff_t)(8)) : "v1", "memory");
asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9][t11]), "r"((ptrdiff_t)(8)) : "v2", "memory");
asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
asm volatile("vse32.v v1, (%0)" :  : "r"(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2]) : "memory");
}
rv_odd196+=2*(int)rv_vl198;}
t11=rv_saved199;
}
}
t11+=(int)rv_vl162*1;
}
}
}
}
}
}
}
}
}

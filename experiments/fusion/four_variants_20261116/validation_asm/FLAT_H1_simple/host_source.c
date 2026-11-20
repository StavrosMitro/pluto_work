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
size_t rv_region7_vl=16;float vr[32][16];
for(v_origin=0;v_origin<=(0)+272;v_origin+=16){
for(size_t z=0;z<rv_region7_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][v_origin])+z*(4));
for(t9 = 0;t9 <= 63;t9++){
for(size_t z=0;z<rv_region7_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[0][z]);
}
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin])[z]=vr[0][z];
}
}
{
long v_origin;
size_t rv_region8_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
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
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region21_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t5][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[3][z];
}
}
bn_sqsum[t5]=vr[0][0];
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl22=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v23=f_load(&bn_sqsum[t5],4,rv_vl22);
fv rv_v24=f_splat((float)(1.0f / 8192),rv_vl22);
fv rv_v25=f_mul(rv_v23,rv_v24,rv_vl22);
f_store(&bn_var[t5],4,rv_v25,rv_vl22);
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
size_t rv_vl26=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v27=f_load(&R[0][t5][t7],4,rv_vl26);
fv rv_v28=f_splat((float)(bn_mean[t5]),rv_vl26);
fv rv_v29=f_sub(rv_v27,rv_v28,rv_vl26);
fv rv_v30=f_splat((float)(bn_invstd[0][t5]),rv_vl26);
fv rv_v31=f_mul(rv_v29,rv_v30,rv_vl26);
f_store(&Xnorm[0][t5][0][t7],4,rv_v31,rv_vl26);
fv rv_v32=f_splat((float)(bn_gamma[t5]),rv_vl26);
fv rv_v33=f_mul(rv_v32,rv_v31,rv_vl26);
fv rv_v34=f_splat((float)(bn_beta[t5]),rv_vl26);
fv rv_v35=f_add(rv_v33,rv_v34,rv_vl26);
f_store(&Y[0][t5][0][t7],4,rv_v35,rv_vl26);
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
size_t rv_vl36=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v37=f_load(&R[0][t5][((18 * 2) * t4) + t9],4,rv_vl36);
fv rv_v38=f_splat((float)(bn_mean[t5]),rv_vl36);
fv rv_v39=f_sub(rv_v37,rv_v38,rv_vl36);
fv rv_v40=f_splat((float)(bn_invstd[0][t5]),rv_vl36);
fv rv_v41=f_mul(rv_v39,rv_v40,rv_vl36);
f_store(&Xnorm[0][t5][2 * t4][t9],4,rv_v41,rv_vl36);
fv rv_v42=f_splat((float)(bn_gamma[t5]),rv_vl36);
fv rv_v43=f_mul(rv_v42,rv_v41,rv_vl36);
fv rv_v44=f_splat((float)(bn_beta[t5]),rv_vl36);
fv rv_v45=f_add(rv_v43,rv_v44,rv_vl36);
f_store(&Y[0][t5][2 * t4][t9],4,rv_v45,rv_vl36);
}
t9+=(int)rv_vl36*1;
}
}
Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl46=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v47=f_load(&R[0][t5][(18 * ((2 * t4) + 1)) + t9],4,rv_vl46);
fv rv_v48=f_splat((float)(bn_mean[t5]),rv_vl46);
fv rv_v49=f_sub(rv_v47,rv_v48,rv_vl46);
fv rv_v50=f_splat((float)(bn_invstd[0][t5]),rv_vl46);
fv rv_v51=f_mul(rv_v49,rv_v50,rv_vl46);
f_store(&Xnorm[0][t5][(2 * t4) + 1][t9],4,rv_v51,rv_vl46);
fv rv_v52=f_splat((float)(bn_gamma[t5]),rv_vl46);
fv rv_v53=f_mul(rv_v52,rv_v51,rv_vl46);
fv rv_v54=f_splat((float)(bn_beta[t5]),rv_vl46);
fv rv_v55=f_add(rv_v53,rv_v54,rv_vl46);
f_store(&Y[0][t5][(2 * t4) + 1][t9],4,rv_v55,rv_vl46);
}
{
int rv_saved59=t9;int rv_end57=t9+(int)rv_vl46-1;
for(int rv_odd56=t9+((t9%2)==0);rv_odd56<=rv_end57;){
size_t rv_vl58=f_vl((size_t)((rv_end57-rv_odd56)/2+1));t9=rv_odd56;
{
fv rv_v60=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl58);
fv rv_v61=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl58);
mv rv_v62=f_ge(rv_v60,rv_v61,rv_vl58);
fv rv_v63=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl58);
mv rv_v64=f_ge(rv_v60,rv_v63,rv_vl58);
mv rv_v65=m_and(rv_v62,rv_v64,rv_vl58);
fv rv_v66=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl58);
mv rv_v67=f_ge(rv_v60,rv_v66,rv_vl58);
mv rv_v68=m_and(rv_v65,rv_v67,rv_vl58);
iv rv_v69=i_splat((int32_t)(0),rv_vl58);
mv rv_v70=f_ge(rv_v61,rv_v63,rv_vl58);
mv rv_v71=f_ge(rv_v61,rv_v66,rv_vl58);
mv rv_v72=m_and(rv_v70,rv_v71,rv_vl58);
iv rv_v73=i_splat((int32_t)(2),rv_vl58);
mv rv_v74=f_ge(rv_v63,rv_v66,rv_vl58);
iv rv_v75=i_splat((int32_t)(1),rv_vl58);
iv rv_v76=i_splat((int32_t)(3),rv_vl58);
iv rv_v77=i_sel(rv_v76,rv_v75,rv_v74,rv_vl58);
iv rv_v78=i_sel(rv_v77,rv_v73,rv_v72,rv_vl58);
iv rv_v79=i_sel(rv_v78,rv_v69,rv_v68,rv_vl58);
i_store(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v79,rv_vl58);
}
rv_odd56+=2*(int)rv_vl58;}
t9=rv_saved59;
}
{
int rv_saved83=t9;int rv_end81=t9+(int)rv_vl46-1;
for(int rv_odd80=t9+((t9%2)==0);rv_odd80<=rv_end81;){
size_t rv_vl82=f_vl((size_t)((rv_end81-rv_odd80)/2+1));t9=rv_odd80;
{
fv rv_v84=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl82);
fv rv_v85=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl82);
mv rv_v86=f_ge(rv_v84,rv_v85,rv_vl82);
fv rv_v87=f_sel(rv_v85,rv_v84,rv_v86,rv_vl82);
fv rv_v88=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl82);
fv rv_v89=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl82);
mv rv_v90=f_ge(rv_v88,rv_v89,rv_vl82);
fv rv_v91=f_sel(rv_v89,rv_v88,rv_v90,rv_vl82);
mv rv_v92=f_ge(rv_v87,rv_v91,rv_vl82);
fv rv_v93=f_sel(rv_v91,rv_v87,rv_v92,rv_vl82);
f_store(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v93,rv_vl82);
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
size_t rv_vl94=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v95=f_load(&R[0][t5][(18 * 1) + t9],4,rv_vl94);
fv rv_v96=f_splat((float)(bn_mean[t5]),rv_vl94);
fv rv_v97=f_sub(rv_v95,rv_v96,rv_vl94);
fv rv_v98=f_splat((float)(bn_invstd[0][t5]),rv_vl94);
fv rv_v99=f_mul(rv_v97,rv_v98,rv_vl94);
f_store(&Xnorm[0][t5][1][t9],4,rv_v99,rv_vl94);
fv rv_v100=f_splat((float)(bn_gamma[t5]),rv_vl94);
fv rv_v101=f_mul(rv_v100,rv_v99,rv_vl94);
fv rv_v102=f_splat((float)(bn_beta[t5]),rv_vl94);
fv rv_v103=f_add(rv_v101,rv_v102,rv_vl94);
f_store(&Y[0][t5][1][t9],4,rv_v103,rv_vl94);
}
{
int rv_saved107=t9;int rv_end105=t9+(int)rv_vl94-1;
for(int rv_odd104=t9+((t9%2)==0);rv_odd104<=rv_end105;){
size_t rv_vl106=f_vl((size_t)((rv_end105-rv_odd104)/2+1));t9=rv_odd104;
{
fv rv_v108=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl106);
fv rv_v109=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl106);
mv rv_v110=f_ge(rv_v108,rv_v109,rv_vl106);
fv rv_v111=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl106);
mv rv_v112=f_ge(rv_v108,rv_v111,rv_vl106);
mv rv_v113=m_and(rv_v110,rv_v112,rv_vl106);
fv rv_v114=f_load(&Y[0][t5][1][t9],8,rv_vl106);
mv rv_v115=f_ge(rv_v108,rv_v114,rv_vl106);
mv rv_v116=m_and(rv_v113,rv_v115,rv_vl106);
iv rv_v117=i_splat((int32_t)(0),rv_vl106);
mv rv_v118=f_ge(rv_v109,rv_v111,rv_vl106);
mv rv_v119=f_ge(rv_v109,rv_v114,rv_vl106);
mv rv_v120=m_and(rv_v118,rv_v119,rv_vl106);
iv rv_v121=i_splat((int32_t)(2),rv_vl106);
mv rv_v122=f_ge(rv_v111,rv_v114,rv_vl106);
iv rv_v123=i_splat((int32_t)(1),rv_vl106);
iv rv_v124=i_splat((int32_t)(3),rv_vl106);
iv rv_v125=i_sel(rv_v124,rv_v123,rv_v122,rv_vl106);
iv rv_v126=i_sel(rv_v125,rv_v121,rv_v120,rv_vl106);
iv rv_v127=i_sel(rv_v126,rv_v117,rv_v116,rv_vl106);
i_store(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v127,rv_vl106);
}
rv_odd104+=2*(int)rv_vl106;}
t9=rv_saved107;
}
{
int rv_saved131=t9;int rv_end129=t9+(int)rv_vl94-1;
for(int rv_odd128=t9+((t9%2)==0);rv_odd128<=rv_end129;){
size_t rv_vl130=f_vl((size_t)((rv_end129-rv_odd128)/2+1));t9=rv_odd128;
{
fv rv_v132=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl130);
fv rv_v133=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl130);
mv rv_v134=f_ge(rv_v132,rv_v133,rv_vl130);
fv rv_v135=f_sel(rv_v133,rv_v132,rv_v134,rv_vl130);
fv rv_v136=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl130);
fv rv_v137=f_load(&Y[0][t5][1][t9],8,rv_vl130);
mv rv_v138=f_ge(rv_v136,rv_v137,rv_vl130);
fv rv_v139=f_sel(rv_v137,rv_v136,rv_v138,rv_vl130);
mv rv_v140=f_ge(rv_v135,rv_v139,rv_vl130);
fv rv_v141=f_sel(rv_v139,rv_v135,rv_v140,rv_vl130);
f_store(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v141,rv_vl130);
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
size_t rv_vl142=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v143=f_splat((float)(1.0f - 0.1f),rv_vl142);
fv rv_v144=f_load(&bn_running_var[t5],4,rv_vl142);
fv rv_v145=f_mul(rv_v143,rv_v144,rv_vl142);
fv rv_v146=f_splat((float)(0.1f),rv_vl142);
fv rv_v147=f_load(&bn_var[t5],4,rv_vl142);
fv rv_v148=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl142);
fv rv_v149=f_mul(rv_v147,rv_v148,rv_vl142);
fv rv_v150=f_mul(rv_v146,rv_v149,rv_vl142);
fv rv_v151=f_add(rv_v145,rv_v150,rv_vl142);
f_store(&bn_running_var[t5],4,rv_v151,rv_vl142);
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
size_t rv_vl152=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v153=f_load(&R[t7 - 62][t5][t9],4,rv_vl152);
fv rv_v154=f_splat((float)(bn_mean[t5]),rv_vl152);
fv rv_v155=f_sub(rv_v153,rv_v154,rv_vl152);
fv rv_v156=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl152);
fv rv_v157=f_mul(rv_v155,rv_v156,rv_vl152);
f_store(&Xnorm[t7 - 62][t5][0][t9],4,rv_v157,rv_vl152);
fv rv_v158=f_splat((float)(bn_gamma[t5]),rv_vl152);
fv rv_v159=f_mul(rv_v158,rv_v157,rv_vl152);
fv rv_v160=f_splat((float)(bn_beta[t5]),rv_vl152);
fv rv_v161=f_add(rv_v159,rv_v160,rv_vl152);
f_store(&Y[t7 - 62][t5][0][t9],4,rv_v161,rv_vl152);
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
size_t rv_vl162=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v163=f_load(&R[t7 - 62][t5][(18 * t9) + t11],4,rv_vl162);
fv rv_v164=f_splat((float)(bn_mean[t5]),rv_vl162);
fv rv_v165=f_sub(rv_v163,rv_v164,rv_vl162);
fv rv_v166=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl162);
fv rv_v167=f_mul(rv_v165,rv_v166,rv_vl162);
f_store(&Xnorm[t7 - 62][t5][t9][t11],4,rv_v167,rv_vl162);
fv rv_v168=f_splat((float)(bn_gamma[t5]),rv_vl162);
fv rv_v169=f_mul(rv_v168,rv_v167,rv_vl162);
fv rv_v170=f_splat((float)(bn_beta[t5]),rv_vl162);
fv rv_v171=f_add(rv_v169,rv_v170,rv_vl162);
f_store(&Y[t7 - 62][t5][t9][t11],4,rv_v171,rv_vl162);
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved175=t11;int rv_end173=t11+(int)rv_vl162-1;
for(int rv_odd172=t11+((t11%2)==0);rv_odd172<=rv_end173;){
size_t rv_vl174=f_vl((size_t)((rv_end173-rv_odd172)/2+1));t11=rv_odd172;
{
fv rv_v176=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl174);
fv rv_v177=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl174);
mv rv_v178=f_ge(rv_v176,rv_v177,rv_vl174);
fv rv_v179=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl174);
mv rv_v180=f_ge(rv_v176,rv_v179,rv_vl174);
mv rv_v181=m_and(rv_v178,rv_v180,rv_vl174);
fv rv_v182=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl174);
mv rv_v183=f_ge(rv_v176,rv_v182,rv_vl174);
mv rv_v184=m_and(rv_v181,rv_v183,rv_vl174);
iv rv_v185=i_splat((int32_t)(0),rv_vl174);
mv rv_v186=f_ge(rv_v177,rv_v179,rv_vl174);
mv rv_v187=f_ge(rv_v177,rv_v182,rv_vl174);
mv rv_v188=m_and(rv_v186,rv_v187,rv_vl174);
iv rv_v189=i_splat((int32_t)(2),rv_vl174);
mv rv_v190=f_ge(rv_v179,rv_v182,rv_vl174);
iv rv_v191=i_splat((int32_t)(1),rv_vl174);
iv rv_v192=i_splat((int32_t)(3),rv_vl174);
iv rv_v193=i_sel(rv_v192,rv_v191,rv_v190,rv_vl174);
iv rv_v194=i_sel(rv_v193,rv_v189,rv_v188,rv_vl174);
iv rv_v195=i_sel(rv_v194,rv_v185,rv_v184,rv_vl174);
i_store(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v195,rv_vl174);
}
rv_odd172+=2*(int)rv_vl174;}
t11=rv_saved175;
}
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved199=t11;int rv_end197=t11+(int)rv_vl162-1;
for(int rv_odd196=t11+((t11%2)==0);rv_odd196<=rv_end197;){
size_t rv_vl198=f_vl((size_t)((rv_end197-rv_odd196)/2+1));t11=rv_odd196;
{
fv rv_v200=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl198);
fv rv_v201=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl198);
mv rv_v202=f_ge(rv_v200,rv_v201,rv_vl198);
fv rv_v203=f_sel(rv_v201,rv_v200,rv_v202,rv_vl198);
fv rv_v204=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl198);
fv rv_v205=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl198);
mv rv_v206=f_ge(rv_v204,rv_v205,rv_vl198);
fv rv_v207=f_sel(rv_v205,rv_v204,rv_v206,rv_vl198);
mv rv_v208=f_ge(rv_v203,rv_v207,rv_vl198);
fv rv_v209=f_sel(rv_v207,rv_v203,rv_v208,rv_vl198);
f_store(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v209,rv_vl198);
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

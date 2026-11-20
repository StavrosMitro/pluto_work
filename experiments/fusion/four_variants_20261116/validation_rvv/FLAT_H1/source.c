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
for(t9 = 0;t9 <= 63;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
for(t13 = (2 * t9) + (2 * t11);t13 <= (((2 * t9) + (2 * t11)) + 2);t13++){
{
t15 = 0;
while(t15<=(287)){
size_t rv_vl7=f_vl((size_t)(((287)-t15)/1+1));
{
fv rv_v8=f_load(&I[t7][t9][((((-38) * t9) + (16 * t11)) + t13) + t15],4,rv_vl7);
fv rv_v9=f_splat((float)(W[t5][t9][((-2) * t9) + t11][(((-2) * t9) - (2 * t11)) + t13]),rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
fv rv_v11=f_load(&O[t7][t5][t15],4,rv_vl7);
fv rv_v12=f_add(rv_v11,rv_v10,rv_vl7);
f_store(&O[t7][t5][t15],4,rv_v12,rv_vl7);
}
t15+=(int)rv_vl7*1;
}
}
}
}
}
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl13=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v14=f_load(&O[t7][t5][t9],4,rv_vl13);
fv rv_v15=f_splat((float)(0.0f),rv_vl13);
mv rv_v16=f_gt(rv_v14,rv_v15,rv_vl13);
fv rv_v17=f_sel(rv_v15,rv_v14,rv_v16,rv_vl13);
f_store(&R[t7][t5][t9],4,rv_v17,rv_vl13);
}
t9+=(int)rv_vl13*1;
}
}
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl18=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v19=f_load(&R[t7][t5][(3 * t9) + t11],4,rv_vl18);
bn_sum[t5]=f_red(rv_v19,bn_sum[t5],rv_vl18);
}
t11+=(int)rv_vl18*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl20=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v21=f_load(&bn_sum[t5],4,rv_vl20);
fv rv_v22=f_splat((float)(1.0f / 8192),rv_vl20);
fv rv_v23=f_mul(rv_v21,rv_v22,rv_vl20);
f_store(&bn_mean[t5],4,rv_v23,rv_vl20);
}
t5+=(int)rv_vl20*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl24=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v25=f_splat((float)(1.0f - 0.1f),rv_vl24);
fv rv_v26=f_load(&bn_running_mean[t5],4,rv_vl24);
fv rv_v27=f_mul(rv_v25,rv_v26,rv_vl24);
fv rv_v28=f_splat((float)(0.1f),rv_vl24);
fv rv_v29=f_load(&bn_mean[t5],4,rv_vl24);
fv rv_v30=f_mul(rv_v28,rv_v29,rv_vl24);
fv rv_v31=f_add(rv_v27,rv_v30,rv_vl24);
f_store(&bn_running_mean[t5],4,rv_v31,rv_vl24);
}
t5+=(int)rv_vl24*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl32=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v33=f_load(&R[t7 - 31][t5][(3 * t9) + t11],4,rv_vl32);
fv rv_v34=f_splat((float)(bn_mean[t5]),rv_vl32);
fv rv_v35=f_sub(rv_v33,rv_v34,rv_vl32);
fv rv_v36=f_mul(rv_v35,rv_v35,rv_vl32);
bn_sqsum[t5]=f_red(rv_v36,bn_sqsum[t5],rv_vl32);
}
t11+=(int)rv_vl32*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl37=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v38=f_load(&bn_sqsum[t5],4,rv_vl37);
fv rv_v39=f_splat((float)(1.0f / 8192),rv_vl37);
fv rv_v40=f_mul(rv_v38,rv_v39,rv_vl37);
f_store(&bn_var[t5],4,rv_v40,rv_vl37);
}
t5+=(int)rv_vl37*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = 2 * t4;
while(t7<=((2 * t4) + 1)){
size_t rv_vl41=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v42=f_load(&R[0][t5][t7],4,rv_vl41);
fv rv_v43=f_splat((float)(bn_mean[t5]),rv_vl41);
fv rv_v44=f_sub(rv_v42,rv_v43,rv_vl41);
fv rv_v45=f_splat((float)(bn_invstd[0][t5]),rv_vl41);
fv rv_v46=f_mul(rv_v44,rv_v45,rv_vl41);
f_store(&Xnorm[0][t5][0][t7],4,rv_v46,rv_vl41);
fv rv_v47=f_splat((float)(bn_gamma[t5]),rv_vl41);
fv rv_v48=f_mul(rv_v47,rv_v46,rv_vl41);
fv rv_v49=f_splat((float)(bn_beta[t5]),rv_vl41);
fv rv_v50=f_add(rv_v48,rv_v49,rv_vl41);
f_store(&Y[0][t5][0][t7],4,rv_v50,rv_vl41);
}
t7+=(int)rv_vl41*1;
}
}
}
}
for(t4 = 0;t4 <= 7;t4++){
if(t4 >= 1){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
Xnorm[0][t5][2 * t4][0] = (R[0][t5][(18 * 2) * t4] - bn_mean[t5]) * bn_invstd[0][t5];
;
Y[0][t5][2 * t4][0] = (bn_gamma[t5] * Xnorm[0][t5][2 * t4][0]) + bn_beta[t5];
;
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl51=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v52=f_load(&R[0][t5][((18 * 2) * t4) + t9],4,rv_vl51);
fv rv_v53=f_splat((float)(bn_mean[t5]),rv_vl51);
fv rv_v54=f_sub(rv_v52,rv_v53,rv_vl51);
fv rv_v55=f_splat((float)(bn_invstd[0][t5]),rv_vl51);
fv rv_v56=f_mul(rv_v54,rv_v55,rv_vl51);
f_store(&Xnorm[0][t5][2 * t4][t9],4,rv_v56,rv_vl51);
fv rv_v57=f_splat((float)(bn_gamma[t5]),rv_vl51);
fv rv_v58=f_mul(rv_v57,rv_v56,rv_vl51);
fv rv_v59=f_splat((float)(bn_beta[t5]),rv_vl51);
fv rv_v60=f_add(rv_v58,rv_v59,rv_vl51);
f_store(&Y[0][t5][2 * t4][t9],4,rv_v60,rv_vl51);
}
t9+=(int)rv_vl51*1;
}
}
Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
;
Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
;
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl61=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v62=f_load(&R[0][t5][(18 * ((2 * t4) + 1)) + t9],4,rv_vl61);
fv rv_v63=f_splat((float)(bn_mean[t5]),rv_vl61);
fv rv_v64=f_sub(rv_v62,rv_v63,rv_vl61);
fv rv_v65=f_splat((float)(bn_invstd[0][t5]),rv_vl61);
fv rv_v66=f_mul(rv_v64,rv_v65,rv_vl61);
f_store(&Xnorm[0][t5][(2 * t4) + 1][t9],4,rv_v66,rv_vl61);
fv rv_v67=f_splat((float)(bn_gamma[t5]),rv_vl61);
fv rv_v68=f_mul(rv_v67,rv_v66,rv_vl61);
fv rv_v69=f_splat((float)(bn_beta[t5]),rv_vl61);
fv rv_v70=f_add(rv_v68,rv_v69,rv_vl61);
f_store(&Y[0][t5][(2 * t4) + 1][t9],4,rv_v70,rv_vl61);
}
{
int rv_saved74=t9;int rv_end72=t9+(int)rv_vl61-1;
for(int rv_odd71=t9+((t9%2)==0);rv_odd71<=rv_end72;){
size_t rv_vl73=f_vl((size_t)((rv_end72-rv_odd71)/2+1));t9=rv_odd71;
{
fv rv_v75=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl73);
fv rv_v76=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl73);
mv rv_v77=f_ge(rv_v75,rv_v76,rv_vl73);
fv rv_v78=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl73);
mv rv_v79=f_ge(rv_v75,rv_v78,rv_vl73);
mv rv_v80=m_and(rv_v77,rv_v79,rv_vl73);
fv rv_v81=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl73);
mv rv_v82=f_ge(rv_v75,rv_v81,rv_vl73);
mv rv_v83=m_and(rv_v80,rv_v82,rv_vl73);
iv rv_v84=i_splat((int32_t)(0),rv_vl73);
mv rv_v85=f_ge(rv_v76,rv_v78,rv_vl73);
mv rv_v86=f_ge(rv_v76,rv_v81,rv_vl73);
mv rv_v87=m_and(rv_v85,rv_v86,rv_vl73);
iv rv_v88=i_splat((int32_t)(2),rv_vl73);
mv rv_v89=f_ge(rv_v78,rv_v81,rv_vl73);
iv rv_v90=i_splat((int32_t)(1),rv_vl73);
iv rv_v91=i_splat((int32_t)(3),rv_vl73);
iv rv_v92=i_sel(rv_v91,rv_v90,rv_v89,rv_vl73);
iv rv_v93=i_sel(rv_v92,rv_v88,rv_v87,rv_vl73);
iv rv_v94=i_sel(rv_v93,rv_v84,rv_v83,rv_vl73);
i_store(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v94,rv_vl73);
}
rv_odd71+=2*(int)rv_vl73;}
t9=rv_saved74;
}
{
int rv_saved98=t9;int rv_end96=t9+(int)rv_vl61-1;
for(int rv_odd95=t9+((t9%2)==0);rv_odd95<=rv_end96;){
size_t rv_vl97=f_vl((size_t)((rv_end96-rv_odd95)/2+1));t9=rv_odd95;
{
fv rv_v99=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl97);
fv rv_v100=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl97);
mv rv_v101=f_ge(rv_v99,rv_v100,rv_vl97);
fv rv_v102=f_sel(rv_v100,rv_v99,rv_v101,rv_vl97);
fv rv_v103=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl97);
fv rv_v104=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl97);
mv rv_v105=f_ge(rv_v103,rv_v104,rv_vl97);
fv rv_v106=f_sel(rv_v104,rv_v103,rv_v105,rv_vl97);
mv rv_v107=f_ge(rv_v102,rv_v106,rv_vl97);
fv rv_v108=f_sel(rv_v106,rv_v102,rv_v107,rv_vl97);
f_store(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v108,rv_vl97);
}
rv_odd95+=2*(int)rv_vl97;}
t9=rv_saved98;
}
t9+=(int)rv_vl61*1;
}
}
}
}
if(t4 == 0){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
Xnorm[0][t5][1][0] = (R[0][t5][18 * 1] - bn_mean[t5]) * bn_invstd[0][t5];
;
Y[0][t5][1][0] = (bn_gamma[t5] * Xnorm[0][t5][1][0]) + bn_beta[t5];
;
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl109=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v110=f_load(&R[0][t5][(18 * 1) + t9],4,rv_vl109);
fv rv_v111=f_splat((float)(bn_mean[t5]),rv_vl109);
fv rv_v112=f_sub(rv_v110,rv_v111,rv_vl109);
fv rv_v113=f_splat((float)(bn_invstd[0][t5]),rv_vl109);
fv rv_v114=f_mul(rv_v112,rv_v113,rv_vl109);
f_store(&Xnorm[0][t5][1][t9],4,rv_v114,rv_vl109);
fv rv_v115=f_splat((float)(bn_gamma[t5]),rv_vl109);
fv rv_v116=f_mul(rv_v115,rv_v114,rv_vl109);
fv rv_v117=f_splat((float)(bn_beta[t5]),rv_vl109);
fv rv_v118=f_add(rv_v116,rv_v117,rv_vl109);
f_store(&Y[0][t5][1][t9],4,rv_v118,rv_vl109);
}
{
int rv_saved122=t9;int rv_end120=t9+(int)rv_vl109-1;
for(int rv_odd119=t9+((t9%2)==0);rv_odd119<=rv_end120;){
size_t rv_vl121=f_vl((size_t)((rv_end120-rv_odd119)/2+1));t9=rv_odd119;
{
fv rv_v123=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl121);
fv rv_v124=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl121);
mv rv_v125=f_ge(rv_v123,rv_v124,rv_vl121);
fv rv_v126=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl121);
mv rv_v127=f_ge(rv_v123,rv_v126,rv_vl121);
mv rv_v128=m_and(rv_v125,rv_v127,rv_vl121);
fv rv_v129=f_load(&Y[0][t5][1][t9],8,rv_vl121);
mv rv_v130=f_ge(rv_v123,rv_v129,rv_vl121);
mv rv_v131=m_and(rv_v128,rv_v130,rv_vl121);
iv rv_v132=i_splat((int32_t)(0),rv_vl121);
mv rv_v133=f_ge(rv_v124,rv_v126,rv_vl121);
mv rv_v134=f_ge(rv_v124,rv_v129,rv_vl121);
mv rv_v135=m_and(rv_v133,rv_v134,rv_vl121);
iv rv_v136=i_splat((int32_t)(2),rv_vl121);
mv rv_v137=f_ge(rv_v126,rv_v129,rv_vl121);
iv rv_v138=i_splat((int32_t)(1),rv_vl121);
iv rv_v139=i_splat((int32_t)(3),rv_vl121);
iv rv_v140=i_sel(rv_v139,rv_v138,rv_v137,rv_vl121);
iv rv_v141=i_sel(rv_v140,rv_v136,rv_v135,rv_vl121);
iv rv_v142=i_sel(rv_v141,rv_v132,rv_v131,rv_vl121);
i_store(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v142,rv_vl121);
}
rv_odd119+=2*(int)rv_vl121;}
t9=rv_saved122;
}
{
int rv_saved146=t9;int rv_end144=t9+(int)rv_vl109-1;
for(int rv_odd143=t9+((t9%2)==0);rv_odd143<=rv_end144;){
size_t rv_vl145=f_vl((size_t)((rv_end144-rv_odd143)/2+1));t9=rv_odd143;
{
fv rv_v147=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl145);
fv rv_v148=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl145);
mv rv_v149=f_ge(rv_v147,rv_v148,rv_vl145);
fv rv_v150=f_sel(rv_v148,rv_v147,rv_v149,rv_vl145);
fv rv_v151=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl145);
fv rv_v152=f_load(&Y[0][t5][1][t9],8,rv_vl145);
mv rv_v153=f_ge(rv_v151,rv_v152,rv_vl145);
fv rv_v154=f_sel(rv_v152,rv_v151,rv_v153,rv_vl145);
mv rv_v155=f_ge(rv_v150,rv_v154,rv_vl145);
fv rv_v156=f_sel(rv_v154,rv_v150,rv_v155,rv_vl145);
f_store(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v156,rv_vl145);
}
rv_odd143+=2*(int)rv_vl145;}
t9=rv_saved146;
}
t9+=(int)rv_vl109*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl157=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v158=f_splat((float)(1.0f - 0.1f),rv_vl157);
fv rv_v159=f_load(&bn_running_var[t5],4,rv_vl157);
fv rv_v160=f_mul(rv_v158,rv_v159,rv_vl157);
fv rv_v161=f_splat((float)(0.1f),rv_vl157);
fv rv_v162=f_load(&bn_var[t5],4,rv_vl157);
fv rv_v163=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl157);
fv rv_v164=f_mul(rv_v162,rv_v163,rv_vl157);
fv rv_v165=f_mul(rv_v161,rv_v164,rv_vl157);
fv rv_v166=f_add(rv_v160,rv_v165,rv_vl157);
f_store(&bn_running_var[t5],4,rv_v166,rv_vl157);
}
t5+=(int)rv_vl157*1;
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
;
{
t9 = 0;
while(t9<=(15)){
size_t rv_vl167=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v168=f_load(&R[t7 - 62][t5][t9],4,rv_vl167);
fv rv_v169=f_splat((float)(bn_mean[t5]),rv_vl167);
fv rv_v170=f_sub(rv_v168,rv_v169,rv_vl167);
fv rv_v171=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl167);
fv rv_v172=f_mul(rv_v170,rv_v171,rv_vl167);
f_store(&Xnorm[t7 - 62][t5][0][t9],4,rv_v172,rv_vl167);
fv rv_v173=f_splat((float)(bn_gamma[t5]),rv_vl167);
fv rv_v174=f_mul(rv_v173,rv_v172,rv_vl167);
fv rv_v175=f_splat((float)(bn_beta[t5]),rv_vl167);
fv rv_v176=f_add(rv_v174,rv_v175,rv_vl167);
f_store(&Y[t7 - 62][t5][0][t9],4,rv_v176,rv_vl167);
}
t9+=(int)rv_vl167*1;
}
}
for(t9 = 1;t9 <= 15;t9++){
Xnorm[t7 - 62][t5][t9][0] = (R[t7 - 62][t5][18 * t9] - bn_mean[t5]) * bn_invstd[t7 - 62][t5];
;
Y[t7 - 62][t5][t9][0] = (bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][0]) + bn_beta[t5];
;
{
t11 = 1;
while(t11<=(15)){
size_t rv_vl177=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v178=f_load(&R[t7 - 62][t5][(18 * t9) + t11],4,rv_vl177);
fv rv_v179=f_splat((float)(bn_mean[t5]),rv_vl177);
fv rv_v180=f_sub(rv_v178,rv_v179,rv_vl177);
fv rv_v181=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl177);
fv rv_v182=f_mul(rv_v180,rv_v181,rv_vl177);
f_store(&Xnorm[t7 - 62][t5][t9][t11],4,rv_v182,rv_vl177);
fv rv_v183=f_splat((float)(bn_gamma[t5]),rv_vl177);
fv rv_v184=f_mul(rv_v183,rv_v182,rv_vl177);
fv rv_v185=f_splat((float)(bn_beta[t5]),rv_vl177);
fv rv_v186=f_add(rv_v184,rv_v185,rv_vl177);
f_store(&Y[t7 - 62][t5][t9][t11],4,rv_v186,rv_vl177);
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved190=t11;int rv_end188=t11+(int)rv_vl177-1;
for(int rv_odd187=t11+((t11%2)==0);rv_odd187<=rv_end188;){
size_t rv_vl189=f_vl((size_t)((rv_end188-rv_odd187)/2+1));t11=rv_odd187;
{
fv rv_v191=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl189);
fv rv_v192=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl189);
mv rv_v193=f_ge(rv_v191,rv_v192,rv_vl189);
fv rv_v194=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl189);
mv rv_v195=f_ge(rv_v191,rv_v194,rv_vl189);
mv rv_v196=m_and(rv_v193,rv_v195,rv_vl189);
fv rv_v197=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl189);
mv rv_v198=f_ge(rv_v191,rv_v197,rv_vl189);
mv rv_v199=m_and(rv_v196,rv_v198,rv_vl189);
iv rv_v200=i_splat((int32_t)(0),rv_vl189);
mv rv_v201=f_ge(rv_v192,rv_v194,rv_vl189);
mv rv_v202=f_ge(rv_v192,rv_v197,rv_vl189);
mv rv_v203=m_and(rv_v201,rv_v202,rv_vl189);
iv rv_v204=i_splat((int32_t)(2),rv_vl189);
mv rv_v205=f_ge(rv_v194,rv_v197,rv_vl189);
iv rv_v206=i_splat((int32_t)(1),rv_vl189);
iv rv_v207=i_splat((int32_t)(3),rv_vl189);
iv rv_v208=i_sel(rv_v207,rv_v206,rv_v205,rv_vl189);
iv rv_v209=i_sel(rv_v208,rv_v204,rv_v203,rv_vl189);
iv rv_v210=i_sel(rv_v209,rv_v200,rv_v199,rv_vl189);
i_store(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v210,rv_vl189);
}
rv_odd187+=2*(int)rv_vl189;}
t11=rv_saved190;
}
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved214=t11;int rv_end212=t11+(int)rv_vl177-1;
for(int rv_odd211=t11+((t11%2)==0);rv_odd211<=rv_end212;){
size_t rv_vl213=f_vl((size_t)((rv_end212-rv_odd211)/2+1));t11=rv_odd211;
{
fv rv_v215=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl213);
fv rv_v216=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl213);
mv rv_v217=f_ge(rv_v215,rv_v216,rv_vl213);
fv rv_v218=f_sel(rv_v216,rv_v215,rv_v217,rv_vl213);
fv rv_v219=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl213);
fv rv_v220=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl213);
mv rv_v221=f_ge(rv_v219,rv_v220,rv_vl213);
fv rv_v222=f_sel(rv_v220,rv_v219,rv_v221,rv_vl213);
mv rv_v223=f_ge(rv_v218,rv_v222,rv_vl213);
fv rv_v224=f_sel(rv_v222,rv_v218,rv_v223,rv_vl213);
f_store(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v224,rv_vl213);
}
rv_odd211+=2*(int)rv_vl213;}
t11=rv_saved214;
}
}
t11+=(int)rv_vl177*1;
}
}
}
}
}
}
}
}
}

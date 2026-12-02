/* Actual prior fused forward+ReLU output, then training BN in one SCoP.
 * FC1 uses BN5 over batch only, S=1; convolutions use spatial BN.
 * No tiling, unrolling or RVV generation. All intermediate outputs retained.
 */
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][18][18][64],W[3][3][64][64],bias[64],O[32][16][16][64],R[32][16][16][64];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][16][16][64],Y[32][16][16][64];
float P[32][8][8][64];
int PoolIdx[32][8][8][64];
void forward_relu_bn_pool(void) {
/* Independently fused conv+ReLU: retained unchanged. */
{



  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26;
 register int orig_lbv, orig_ubv;


  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=15;t2++) {
    for (t3=0;t3<=15;t3++) {
      for (t4=0;t4<=63;t4++) {
        O[t1][t2][t3][t4] = bias[t4];;
        for (t5=0;t5<=2;t5++) {
          for (t6=2*t5;t6<=2*t5+2;t6++) {
            for (t8=0;t8<=63;t8++) {
              O[t1][t2][t3][t4] += (I[t1][t2 + t5][t3 - 2 * t5 + t6][t8] * W[t5][-2 * t5 + t6][t8][t4]);;
            }
          }
        }
        R[t1][t2][t3][t4] = ((O[t1][t2][t3][t4] > 0.0f) ? O[t1][t2][t3][t4] : 0.0f);;
      }
    }
  }
}

}
/* Only this BN+pool region participates in the new fusion. */
{

#pragma scop



  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26;
 register int orig_lbv, orig_ubv;

for(int k=0;k<64;k++)
  bn_sum[k]=0.0f;
for(int n=0;n<32;n++)
  for(int y=0;y<16;y++)
    for(int x=0;x<16;x++)
      for(int k=0;k<64;k++)
        bn_sum[k]+=R[n][y][x][k];
for(int k=0;k<64;k++)
  bn_mean[k]=bn_sum[k]*(1.0f/8192);
for(int k=0;k<64;k++)
  bn_sqsum[k]=0.0f;
for(int n=0;n<32;n++)
  for(int y=0;y<16;y++)
    for(int x=0;x<16;x++)
      for(int k=0;k<64;k++)
        bn_sqsum[k]+=(R[n][y][x][k]-bn_mean[k])*(R[n][y][x][k]-bn_mean[k]);
for(int k=0;k<64;k++)
  bn_var[k]=bn_sqsum[k]*(1.0f/8192);
for(int k=0;k<64;k++) {
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)8192/((float)8192-1.0f)));
}
for(int n=0;n<32;n++)
  for(int k=0;k<64;k++)
    bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
for(int n=0;n<32;n++)
  for(int y=0;y<16;y++)
    for(int x=0;x<16;x++)
      for(int k=0;k<64;k++)
        { Xnorm[n][y][x][k]=(R[n][y][x][k]-bn_mean[k])*bn_invstd[n][k];
Y[n][y][x][k]=bn_gamma[k]*Xnorm[n][y][x][k]+bn_beta[k]; }
for(int n=0;n<32;n++) for(int py=0;py<8;py++) for(int px=0;px<8;px++) for(int k=0;k<64;k++) {
P[n][py][px][k]=Y[n][2*py+0][2*px+0][k];
PoolIdx[n][py][px][k]=0;
PoolIdx[n][py][px][k]=(Y[n][2*py+1][2*px+0][k]>P[n][py][px][k])?2:PoolIdx[n][py][px][k];
P[n][py][px][k]=(Y[n][2*py+1][2*px+0][k]>P[n][py][px][k])?Y[n][2*py+1][2*px+0][k]:P[n][py][px][k];
PoolIdx[n][py][px][k]=(Y[n][2*py+0][2*px+1][k]>P[n][py][px][k])?1:PoolIdx[n][py][px][k];
P[n][py][px][k]=(Y[n][2*py+0][2*px+1][k]>P[n][py][px][k])?Y[n][2*py+0][2*px+1][k]:P[n][py][px][k];
PoolIdx[n][py][px][k]=(Y[n][2*py+1][2*px+1][k]>P[n][py][px][k])?3:PoolIdx[n][py][px][k];
P[n][py][px][k]=(Y[n][2*py+1][2*px+1][k]>P[n][py][px][k])?Y[n][2*py+1][2*px+1][k]:P[n][py][px][k];
}
#pragma endscop

}
}

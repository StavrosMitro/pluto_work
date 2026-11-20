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
float I[32][34][34][32],W[3][3][32][32],bias[32],O[32][32][32][32],R[32][32][32][32];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_bn(void) {

  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26;
 register int orig_lbv, orig_ubv;

#pragma scop
for (orig_t13=0;orig_t13<=31;orig_t13++) {
  for (orig_t15=0;orig_t15<=31;orig_t15++) {
    for (orig_t17=0;orig_t17<=31;orig_t17++) {
      orig_lbv=0;
      orig_ubv=31;
#pragma ivdep
#pragma vector always
      for (orig_t25=orig_lbv;orig_t25<=orig_ubv;orig_t25++) {
        O[orig_t13][orig_t15][orig_t17][orig_t25] = bias[orig_t25];;
      }
      for (orig_t20=0;orig_t20<=2;orig_t20++) {
        for (orig_t22=2*orig_t20;orig_t22<=2*orig_t20+2;orig_t22++) {
          for (orig_t24=0;orig_t24<=31;orig_t24++) {
            orig_lbv=0;
            orig_ubv=31;
#pragma ivdep
#pragma vector always
            for (orig_t25=orig_lbv;orig_t25<=orig_ubv;orig_t25++) {
              O[orig_t13][orig_t15][orig_t17][orig_t25] += (I[orig_t13][orig_t15 + orig_t20][orig_t17 - 2 * orig_t20 + orig_t22][orig_t24] * W[orig_t20][-2 * orig_t20 + orig_t22][orig_t24][orig_t25]);;
            }
          }
        }
      }
      orig_lbv=0;
      orig_ubv=31;
#pragma ivdep
#pragma vector always
      for (orig_t25=orig_lbv;orig_t25<=orig_ubv;orig_t25++) {
        R[orig_t13][orig_t15][orig_t17][orig_t25] = ((O[orig_t13][orig_t15][orig_t17][orig_t25] > 0.0f) ? O[orig_t13][orig_t15][orig_t17][orig_t25] : 0.0f);;
      }
    }
  }
}

for(int k=0;k<32;k++)
  bn_sum[k]=0.0f;
for(int n=0;n<32;n++)
  for(int y=0;y<32;y++)
    for(int x=0;x<32;x++)
      for(int k=0;k<32;k++)
        bn_sum[k]+=R[n][y][x][k];
for(int k=0;k<32;k++)
  bn_mean[k]=bn_sum[k]*(1.0f/32768);
for(int k=0;k<32;k++)
  bn_sqsum[k]=0.0f;
for(int n=0;n<32;n++)
  for(int y=0;y<32;y++)
    for(int x=0;x<32;x++)
      for(int k=0;k<32;k++)
        bn_sqsum[k]+=(R[n][y][x][k]-bn_mean[k])*(R[n][y][x][k]-bn_mean[k]);
for(int k=0;k<32;k++)
  bn_var[k]=bn_sqsum[k]*(1.0f/32768);
for(int k=0;k<32;k++) {
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)32768/((float)32768-1.0f)));
}
for(int n=0;n<32;n++)
  for(int k=0;k<32;k++)
    bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
for(int n=0;n<32;n++)
  for(int y=0;y<32;y++)
    for(int x=0;x<32;x++)
      for(int k=0;k<32;k++)
        { Xnorm[n][y][x][k]=(R[n][y][x][k]-bn_mean[k])*bn_invstd[n][k];
Y[n][y][x][k]=bn_gamma[k]*Xnorm[n][y][x][k]+bn_beta[k]; }
#pragma endscop
}

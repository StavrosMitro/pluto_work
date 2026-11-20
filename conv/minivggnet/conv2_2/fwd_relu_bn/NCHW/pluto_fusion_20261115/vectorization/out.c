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
float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
void forward_relu_bn(void) {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18;
 register int lbv, ubv;
for (t5=0;t5<=63;t5++) {
  bn_sqsum[t5] = 0.0f;;
  bn_sum[t5] = 0.0f;;
  for (t7=0;t7<=31;t7++) {
    for (t9=0;t9<=15;t9++) {
      for (t11=0;t11<=15;t11++) {
        O[t7][t5][t9][t11] = bias[t5];;
        for (t13=0;t13<=63;t13++) {
          for (t15=2*t13;t15<=2*t13+2;t15++) {
            for (t17=2*t13+2*t15;t17<=2*t13+2*t15+2;t17++) {
              O[t7][t5][t9][t11] += (I[t7][t13][t9 - 2 * t13 + t15][t11 - 2 * t13 - 2 * t15 + t17] * W[t5][t13][-2 * t13 + t15][-2 * t13 - 2 * t15 + t17]);;
            }
          }
        }
        R[t7][t5][t9][t11] = ((O[t7][t5][t9][t11] > 0.0f) ? O[t7][t5][t9][t11] : 0.0f);;
        bn_sum[t5] += R[t7][t5][t9][t11];;
      }
    }
  }
  bn_mean[t5] = (bn_sum[t5] * (1.0f / 8192));;
  bn_running_mean[t5] = (((1.0f - 0.1f) * bn_running_mean[t5]) + (0.1f * bn_mean[t5]));;
  for (t7=31;t7<=62;t7++) {
    for (t9=15;t9<=30;t9++) {
      for (t11=15;t11<=30;t11++) {
        bn_sqsum[t5] += ((R[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]) * (R[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]));;
      }
    }
  }
  bn_var[t5] = (bn_sqsum[t5] * (1.0f / 8192));;
  bn_invstd[0][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  Xnorm[0][t5][0][0] = ((R[0][t5][0][0] - bn_mean[t5]) * bn_invstd[0][t5]);;
  Y[0][t5][0][0] = ((bn_gamma[t5] * Xnorm[0][t5][0][0]) + bn_beta[t5]);;
  bn_running_var[t5] = (((1.0f - 0.1f) * bn_running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  lbv=31;
  ubv=45;
#pragma ivdep
#pragma vector always
  for (t7=lbv;t7<=ubv;t7++) {
    Xnorm[0][t5][0][t7 - 30] = ((R[0][t5][0][t7 - 30] - bn_mean[t5]) * bn_invstd[0][t5]);;
    Y[0][t5][0][t7 - 30] = ((bn_gamma[t5] * Xnorm[0][t5][0][t7 - 30]) + bn_beta[t5]);;
  }
  for (t7=31;t7<=45;t7++) {
    lbv=30;
    ubv=45;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      Xnorm[0][t5][t7 - 30][t9 - 30] = ((R[0][t5][t7 - 30][t9 - 30] - bn_mean[t5]) * bn_invstd[0][t5]);;
      Y[0][t5][t7 - 30][t9 - 30] = ((bn_gamma[t5] * Xnorm[0][t5][t7 - 30][t9 - 30]) + bn_beta[t5]);;
    }
  }
  for (t7=63;t7<=93;t7++) {
    bn_invstd[t7 - 62][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
    for (t9=30;t9<=45;t9++) {
      lbv=30;
      ubv=45;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        Xnorm[t7 - 62][t5][t9 - 30][t11 - 30] = ((R[t7 - 62][t5][t9 - 30][t11 - 30] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
        Y[t7 - 62][t5][t9 - 30][t11 - 30] = ((bn_gamma[t5] * Xnorm[t7 - 62][t5][t9 - 30][t11 - 30]) + bn_beta[t5]);;
      }
    }
  }
}
}

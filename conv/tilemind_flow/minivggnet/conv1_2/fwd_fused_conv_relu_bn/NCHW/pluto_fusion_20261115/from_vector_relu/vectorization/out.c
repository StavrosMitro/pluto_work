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
float I[32][32][34][34],W[32][32][3][3],bias[32],O[32][32][32][32],R[32][32][32][32];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_bn(void) {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  bn_sqsum[t5] = 0.0f;;
  bn_sum[t5] = 0.0f;;
  for (t7=0;t7<=31;t7++) {
    for (t9=0;t9<=31;t9++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        O[t7][t5][t9][t11] = bias[t5];;
      }
    }
  }
  for (t7=0;t7<=31;t7++) {
    for (t9=0;t9<=31;t9++) {
      for (t11=0;t11<=31;t11++) {
        for (t13=0;t13<=31;t13++) {
          for (t15=2*t11;t15<=2*t11+2;t15++) {
            for (t17=2*t11+2*t15;t17<=2*t11+2*t15+2;t17++) {
              O[t7][t5][t9][t13] += (I[t7][t11][t9 - 2 * t11 + t15][-2 * t11 + t13 - 2 * t15 + t17] * W[t5][t11][-2 * t11 + t15][-2 * t11 - 2 * t15 + t17]);;
            }
          }
        }
      }
    }
  }
  for (t7=0;t7<=31;t7++) {
    for (t9=0;t9<=31;t9++) {
      for (t11=0;t11<=31;t11++) {
        R[t7][t5][t9][t11] = ((O[t7][t5][t9][t11] > 0.0f) ? O[t7][t5][t9][t11] : 0.0f);;
        bn_sum[t5] += R[t7][t5][t9][t11];;
      }
    }
  }
  bn_mean[t5] = (bn_sum[t5] * (1.0f / 32768));;
  bn_running_mean[t5] = (((1.0f - 0.1f) * bn_running_mean[t5]) + (0.1f * bn_mean[t5]));;
  for (t7=0;t7<=31;t7++) {
    for (t9=0;t9<=31;t9++) {
      for (t11=0;t11<=31;t11++) {
        bn_sqsum[t5] += ((R[t7][t5][t9][t11] - bn_mean[t5]) * (R[t7][t5][t9][t11] - bn_mean[t5]));;
      }
    }
  }
  bn_var[t5] = (bn_sqsum[t5] * (1.0f / 32768));;
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t7=lbv;t7<=ubv;t7++) {
    bn_invstd[t7][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  }
  for (t7=0;t7<=31;t7++) {
    for (t9=0;t9<=31;t9++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        Xnorm[t7][t5][t9][t11] = ((R[t7][t5][t9][t11] - bn_mean[t5]) * bn_invstd[t7][t5]);;
        Y[t7][t5][t9][t11] = ((bn_gamma[t5] * Xnorm[t7][t5][t9][t11]) + bn_beta[t5]);;
      }
    }
  }
  bn_running_var[t5] = (((1.0f - 0.1f) * bn_running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

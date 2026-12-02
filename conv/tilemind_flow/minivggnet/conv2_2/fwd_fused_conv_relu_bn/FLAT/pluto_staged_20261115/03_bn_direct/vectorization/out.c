#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][326],W[64][64][3][3],bias[64],O[32][64][288],R[32][64][288];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
void forward_relu_bn_direct(void) {
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7, prior_prior_t8, prior_prior_t9, prior_prior_t10, prior_prior_t11, prior_prior_t12, prior_prior_t13, prior_prior_t14, prior_prior_t15, prior_prior_t16, prior_prior_t17, prior_prior_t18, prior_prior_t19, prior_prior_t20, prior_prior_t21, prior_prior_t22;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
 register int lbv, ubv;
for (t5=0;t5<=63;t5++) {
  bn_sqsum[t5] = 0.0f;;
  bn_sum[t5] = 0.0f;;
  for (t7=0;t7<=31;t7++) {
    lbv=0;
    ubv=287;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      O[t7][t5][t9] = bias[t5];;
    }
    for (t9=0;t9<=63;t9++) {
      for (t11=2*t9;t11<=2*t9+2;t11++) {
        for (t13=0;t13<=287;t13++) {
          for (t15=2*t9+2*t11;t15<=2*t9+2*t11+2;t15++) {
            O[t7][t5][t13] += (I[t7][t9][-38 * t9 + 16 * t11 + t13 + t15] * W[t5][t9][-2 * t9 + t11][-2 * t9 - 2 * t11 + t15]);;
          }
        }
      }
    }
    lbv=0;
    ubv=287;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      R[t7][t5][t9] = ((O[t7][t5][t9] > 0.0f) ? O[t7][t5][t9] : 0.0f);;
    }
    for (t9=0;t9<=15;t9++) {
      for (t11=15*t9;t11<=15*t9+15;t11++) {
        bn_sum[t5] += R[t7][t5][3 * t9 + t11];;
      }
    }
  }
  bn_mean[t5] = (bn_sum[t5] * (1.0f / 8192));;
  bn_running_mean[t5] = (((1.0f - 0.1f) * bn_running_mean[t5]) + (0.1f * bn_mean[t5]));;
  for (t7=31;t7<=62;t7++) {
    for (t9=0;t9<=15;t9++) {
      for (t11=15*t9;t11<=15*t9+15;t11++) {
        bn_sqsum[t5] += ((R[t7 - 31][t5][3 * t9 + t11] - bn_mean[t5]) * (R[t7 - 31][t5][3 * t9 + t11] - bn_mean[t5]));;
      }
    }
  }
  bn_var[t5] = (bn_sqsum[t5] * (1.0f / 8192));;
  bn_invstd[0][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  for (t7=0;t7<=15;t7++) {
    lbv=0;
    ubv=15;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      Xnorm[0][t5][t7][t9] = ((R[0][t5][18 * t7 + t9] - bn_mean[t5]) * bn_invstd[0][t5]);;
      Y[0][t5][t7][t9] = ((bn_gamma[t5] * Xnorm[0][t5][t7][t9]) + bn_beta[t5]);;
    }
  }
  bn_running_var[t5] = (((1.0f - 0.1f) * bn_running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (t7=63;t7<=93;t7++) {
    bn_invstd[t7 - 62][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
    for (t9=0;t9<=15;t9++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        Xnorm[t7 - 62][t5][t9][t11] = ((R[t7 - 62][t5][18 * t9 + t11] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
        Y[t7 - 62][t5][t9][t11] = ((bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][t11]) + bn_beta[t5]);;
      }
    }
  }
}
}

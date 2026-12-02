#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][32][1158],W[32][32][3][3],bias[32],O[32][32][1088],R[32][32][1088];
float D[32][32][32][32];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_compact_bn(void) {
  int prior_prior_prior_prior_t1, prior_prior_prior_prior_t2, prior_prior_prior_prior_t3, prior_prior_prior_prior_t4, prior_prior_prior_prior_t5, prior_prior_prior_prior_t6, prior_prior_prior_prior_t7, prior_prior_prior_prior_t8, prior_prior_prior_prior_t9, prior_prior_prior_prior_t10, prior_prior_prior_prior_t11, prior_prior_prior_prior_t12, prior_prior_prior_prior_t13, prior_prior_prior_prior_t14, prior_prior_prior_prior_t15, prior_prior_prior_prior_t16, prior_prior_prior_prior_t17, prior_prior_prior_prior_t18, prior_prior_prior_prior_t19, prior_prior_prior_prior_t20, prior_prior_prior_prior_t21, prior_prior_prior_prior_t22, prior_prior_prior_prior_t23, prior_prior_prior_prior_t24;
 register int prior_prior_prior_prior_lbv, prior_prior_prior_prior_ubv;
  int prior_prior_prior_t1, prior_prior_prior_t2, prior_prior_prior_t3, prior_prior_prior_t4, prior_prior_prior_t5, prior_prior_prior_t6, prior_prior_prior_t7;
 register int prior_prior_prior_lbv, prior_prior_prior_ubv;
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7, prior_prior_t8, prior_prior_t9, prior_prior_t10, prior_prior_t11, prior_prior_t12, prior_prior_t13, prior_prior_t14, prior_prior_t15, prior_prior_t16, prior_prior_t17, prior_prior_t18, prior_prior_t19, prior_prior_t20, prior_prior_t21, prior_prior_t22, prior_prior_t23, prior_prior_t24;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  bn_sqsum[t5] = 0.0f;;
  bn_sum[t5] = 0.0f;;
  for (t7=0;t7<=31;t7++) {
    lbv=1086;
    ubv=1087;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      O[t5][t7][t9] = bias[t7];;
    }
    for (t9=1086;t9<=1087;t9++) {
      for (t11=0;t11<=31;t11++) {
        for (t13=2*t11;t13<=2*t11+2;t13++) {
          for (t15=2*t11+2*t13;t15<=2*t11+2*t13+2;t15++) {
            O[t5][t7][t9] += (I[t5][t11][t9 - 70 * t11 + 32 * t13 + t15] * W[t7][t11][-2 * t11 + t13][-2 * t11 - 2 * t13 + t15]);;
          }
        }
      }
    }
    lbv=0;
    ubv=1085;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      O[t7][t5][t9] = bias[t5];;
    }
    lbv=1086;
    ubv=1087;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      R[t5][t7][t9] = ((O[t5][t7][t9] > 0.0f) ? O[t5][t7][t9] : 0.0f);;
    }
    for (t9=0;t9<=31;t9++) {
      for (t11=2*t9;t11<=2*t9+2;t11++) {
        for (t13=2*t9+2*t11;t13<=2*t9+2*t11+2;t13++) {
          lbv=0;
          ubv=1085;
#pragma ivdep
#pragma vector always
          for (t15=lbv;t15<=ubv;t15++) {
            O[t7][t5][t15] += (I[t7][t9][-70 * t9 + 32 * t11 + t13 + t15] * W[t5][t9][-2 * t9 + t11][-2 * t9 - 2 * t11 + t13]);;
          }
        }
      }
    }
    lbv=0;
    ubv=1085;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      R[t7][t5][t9] = ((O[t7][t5][t9] > 0.0f) ? O[t7][t5][t9] : 0.0f);;
      D[t7][t5][t9 / 34][t9 % 34] = R[t7][t5][t9];;
    }
    for (t9=0;t9<=31;t9++) {
      for (t11=31*t9;t11<=31*t9+31;t11++) {
        bn_sum[t5] += D[t7][t5][t9][-31 * t9 + t11];;
      }
    }
  }
  bn_mean[t5] = (bn_sum[t5] * (1.0f / 32768));;
  bn_running_mean[t5] = (((1.0f - 0.1f) * bn_running_mean[t5]) + (0.1f * bn_mean[t5]));;
  for (t7=31;t7<=62;t7++) {
    for (t9=0;t9<=31;t9++) {
      for (t11=31*t9;t11<=31*t9+31;t11++) {
        bn_sqsum[t5] += ((D[t7 - 31][t5][t9][-31 * t9 + t11] - bn_mean[t5]) * (D[t7 - 31][t5][t9][-31 * t9 + t11] - bn_mean[t5]));;
      }
    }
  }
  bn_var[t5] = (bn_sqsum[t5] * (1.0f / 32768));;
  bn_invstd[0][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  for (t7=0;t7<=31;t7++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t9=lbv;t9<=ubv;t9++) {
      Xnorm[0][t5][t7][t9] = ((D[0][t5][t7][t9] - bn_mean[t5]) * bn_invstd[0][t5]);;
      Y[0][t5][t7][t9] = ((bn_gamma[t5] * Xnorm[0][t5][t7][t9]) + bn_beta[t5]);;
    }
  }
  bn_running_var[t5] = (((1.0f - 0.1f) * bn_running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
  for (t7=63;t7<=93;t7++) {
    bn_invstd[t7 - 62][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
    for (t9=0;t9<=31;t9++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        Xnorm[t7 - 62][t5][t9][t11] = ((D[t7 - 62][t5][t9][t11] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
        Y[t7 - 62][t5][t9][t11] = ((bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][t11]) + bn_beta[t5]);;
      }
    }
  }
}
}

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
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11, prior_t12, prior_t13, prior_t14, prior_t15, prior_t16, prior_t17, prior_t18, prior_t19, prior_t20, prior_t21, prior_t22, prior_t23, prior_t24;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  bn_sqsum[t1] = 0.0f;;
  bn_sum[t1] = 0.0f;;
  for (t2=0;t2<=31;t2++) {
    lbv=0;
    ubv=1087;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      O[t2][t1][t4] = bias[t1];;
    }
    for (t4=0;t4<=31;t4++) {
      for (t5=2*t4;t5<=2*t4+2;t5++) {
        for (t6=0;t6<=1087;t6++) {
          for (t7=2*t4+2*t5;t7<=2*t4+2*t5+2;t7++) {
            O[t2][t1][t6] += (I[t2][t4][-70 * t4 + 32 * t5 + t7 + t6] * W[t1][t4][-2 * t4 + t5][-2 * t4 - 2 * t5 + t7]);;
          }
        }
      }
    }
    lbv=0;
    ubv=1087;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      R[t2][t1][t4] = ((O[t2][t1][t4] > 0.0f) ? O[t2][t1][t4] : 0.0f);;
    }
    for (t4=0;t4<=31;t4++) {
      for (t5=31*t4;t5<=31*t4+31;t5++) {
        D[t2][t1][t4][(-31*t4+t5)] = R[t2][t1][34 * t4 + (-31*t4+t5)];;
        bn_sum[t1] += D[t2][t1][t4][(-31*t4+t5)];;
      }
    }
  }
  bn_mean[t1] = (bn_sum[t1] * (1.0f / 32768));;
  bn_running_mean[t1] = (((1.0f - 0.1f) * bn_running_mean[t1]) + (0.1f * bn_mean[t1]));;
  for (t2=31;t2<=62;t2++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=31*t4;t5<=31*t4+31;t5++) {
        bn_sqsum[t1] += ((D[(t2-31)][t1][t4][(-31*t4+t5)] - bn_mean[t1]) * (D[(t2-31)][t1][t4][(-31*t4+t5)] - bn_mean[t1]));;
      }
    }
  }
  bn_var[t1] = (bn_sqsum[t1] * (1.0f / 32768));;
  bn_invstd[0][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  for (t4=0;t4<=31;t4++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      Xnorm[0][t1][t4][t5] = ((D[0][t1][t4][t5] - bn_mean[t1]) * bn_invstd[0][t1]);;
      Y[0][t1][t4][t5] = ((bn_gamma[t1] * Xnorm[0][t1][t4][t5]) + bn_beta[t1]);;
    }
  }
  bn_running_var[t1] = (((1.0f - 0.1f) * bn_running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
  for (t2=63;t2<=93;t2++) {
    bn_invstd[(t2-62)][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
    for (t4=0;t4<=31;t4++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        Xnorm[(t2-62)][t1][t4][t5] = ((D[(t2-62)][t1][t4][t5] - bn_mean[t1]) * bn_invstd[(t2-62)][t1]);;
        Y[(t2-62)][t1][t4][t5] = ((bn_gamma[t1] * Xnorm[(t2-62)][t1][t4][t5]) + bn_beta[t1]);;
      }
    }
  }
}
}

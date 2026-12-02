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
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  bn_sqsum[t2] = 0.0f;;
  bn_sum[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        O[t4][t6][t8][t2] = bias[t2];;
      }
    }
  }
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        for (t10=0;t10<=2;t10++) {
          for (t12=2*t10;t12<=2*t10+2;t12++) {
            for (t14=0;t14<=31;t14++) {
              O[t4][t6][t8][t2] += (I[t4][t6 + t10][t8 - 2 * t10 + t12][t14] * W[t10][-2 * t10 + t12][t14][t2]);;
            }
          }
        }
      }
    }
  }
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        R[t4][t6][t8][t2] = ((O[t4][t6][t8][t2] > 0.0f) ? O[t4][t6][t8][t2] : 0.0f);;
        bn_sum[t2] += R[t4][t6][t8][t2];;
      }
    }
  }
  bn_mean[t2] = (bn_sum[t2] * (1.0f / 32768));;
  bn_running_mean[t2] = (((1.0f - 0.1f) * bn_running_mean[t2]) + (0.1f * bn_mean[t2]));;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        bn_sqsum[t2] += ((R[t4][t6][t8][t2] - bn_mean[t2]) * (R[t4][t6][t8][t2] - bn_mean[t2]));;
      }
    }
  }
  bn_var[t2] = (bn_sqsum[t2] * (1.0f / 32768));;
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    bn_invstd[t4][t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
  }
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        Xnorm[t4][t6][t8][t2] = ((R[t4][t6][t8][t2] - bn_mean[t2]) * bn_invstd[t4][t2]);;
        Y[t4][t6][t8][t2] = ((bn_gamma[t2] * Xnorm[t4][t6][t8][t2]) + bn_beta[t2]);;
      }
    }
  }
  bn_running_var[t2] = (((1.0f - 0.1f) * bn_running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

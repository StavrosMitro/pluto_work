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
#pragma scop







for (prior_t1=0;prior_t1<=31;prior_t1++) {
  bn_sqsum[prior_t1] = 0.0f;;
  bn_sum[prior_t1] = 0.0f;;
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        O[prior_t3][prior_t4][prior_t5][prior_t1] = bias[prior_t1];;
      }
    }
  }
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        for (prior_t6=0;prior_t6<=2;prior_t6++) {
          for (prior_t7=2*prior_t6;prior_t7<=2*prior_t6+2;prior_t7++) {
            for (prior_t8=0;prior_t8<=31;prior_t8++) {
              O[prior_t3][prior_t4][prior_t5][prior_t1] += (I[prior_t3][prior_t4 + prior_t6][prior_t5 - 2 * prior_t6 + prior_t7][prior_t8] * W[prior_t6][-2 * prior_t6 + prior_t7][prior_t8][prior_t1]);;
            }
          }
        }
      }
    }
  }
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        R[prior_t3][prior_t4][prior_t5][prior_t1] = ((O[prior_t3][prior_t4][prior_t5][prior_t1] > 0.0f) ? O[prior_t3][prior_t4][prior_t5][prior_t1] : 0.0f);;
        bn_sum[prior_t1] += R[prior_t3][prior_t4][prior_t5][prior_t1];;
      }
    }
  }
  bn_mean[prior_t1] = (bn_sum[prior_t1] * (1.0f / 32768));;
  bn_running_mean[prior_t1] = (((1.0f - 0.1f) * bn_running_mean[prior_t1]) + (0.1f * bn_mean[prior_t1]));;
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        bn_sqsum[prior_t1] += ((R[prior_t3][prior_t4][prior_t5][prior_t1] - bn_mean[prior_t1]) * (R[prior_t3][prior_t4][prior_t5][prior_t1] - bn_mean[prior_t1]));;
      }
    }
  }
  bn_var[prior_t1] = (bn_sqsum[prior_t1] * (1.0f / 32768));;
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    bn_invstd[prior_t3][prior_t1] = (1.0f / sqrtf(bn_var[prior_t1] + 0.00001));;
  }
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        Xnorm[prior_t3][prior_t4][prior_t5][prior_t1] = ((R[prior_t3][prior_t4][prior_t5][prior_t1] - bn_mean[prior_t1]) * bn_invstd[prior_t3][prior_t1]);;
        Y[prior_t3][prior_t4][prior_t5][prior_t1] = ((bn_gamma[prior_t1] * Xnorm[prior_t3][prior_t4][prior_t5][prior_t1]) + bn_beta[prior_t1]);;
      }
    }
  }
  bn_running_var[prior_t1] = (((1.0f - 0.1f) * bn_running_var[prior_t1]) + (0.1f * (bn_var[prior_t1] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}


#pragma endscop
}

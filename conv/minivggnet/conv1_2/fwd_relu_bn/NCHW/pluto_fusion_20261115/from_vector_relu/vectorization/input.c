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
#pragma scop


  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26, orig_t27, orig_t28;
 register int orig_lbv, orig_ubv;

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  bn_sqsum[t1] = 0.0f;;
  bn_sum[t1] = 0.0f;;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[t3][t1][t4][t5] = bias[t1];;
      }
    }
  }
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        for (t6=0;t6<=31;t6++) {
          for (t7=2*t5;t7<=2*t5+2;t7++) {
            for (t8=2*t5+2*t7;t8<=2*t5+2*t7+2;t8++) {
              O[t3][t1][t4][t6] += (I[t3][t5][t4 - 2 * t5 + t7][-2 * t5 - 2 * t7 + t8 + t6] * W[t1][t5][-2 * t5 + t7][-2 * t5 - 2 * t7 + t8]);;
            }
          }
        }
      }
    }
  }
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        R[t3][t1][t4][t5] = ((O[t3][t1][t4][t5] > 0.0f) ? O[t3][t1][t4][t5] : 0.0f);;
        bn_sum[t1] += R[t3][t1][t4][t5];;
      }
    }
  }
  bn_mean[t1] = (bn_sum[t1] * (1.0f / 32768));;
  bn_running_mean[t1] = (((1.0f - 0.1f) * bn_running_mean[t1]) + (0.1f * bn_mean[t1]));;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        bn_sqsum[t1] += ((R[t3][t1][t4][t5] - bn_mean[t1]) * (R[t3][t1][t4][t5] - bn_mean[t1]));;
      }
    }
  }
  bn_var[t1] = (bn_sqsum[t1] * (1.0f / 32768));;
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    bn_invstd[t3][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  }
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        Xnorm[t3][t1][t4][t5] = ((R[t3][t1][t4][t5] - bn_mean[t1]) * bn_invstd[t3][t1]);;
        Y[t3][t1][t4][t5] = ((bn_gamma[t1] * Xnorm[t3][t1][t4][t5]) + bn_beta[t1]);;
      }
    }
  }
  bn_running_var[t1] = (((1.0f - 0.1f) * bn_running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}

#pragma endscop
}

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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18;
 register int lbv, ubv;
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_sqsum[t17] = 0.0f;;
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_sum[t17] = 0.0f;;
}
for (t6=0;t6<=31;t6++) {
  for (t8=0;t8<=31;t8++) {
    for (t10=0;t10<=31;t10++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        O[t6][t8][t10][t17] = bias[t17];;
      }
    }
  }
}
for (t6=0;t6<=31;t6++) {
  for (t8=0;t8<=31;t8++) {
    for (t10=0;t10<=31;t10++) {
      for (t12=0;t12<=2;t12++) {
        for (t14=2*t12;t14<=2*t12+2;t14++) {
          for (t16=0;t16<=31;t16++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t17=lbv;t17<=ubv;t17++) {
              O[t6][t8][t10][t17] += (I[t6][t8 + t12][t10 - 2 * t12 + t14][t16] * W[t12][-2 * t12 + t14][t16][t17]);;
            }
          }
        }
      }
    }
  }
}
for (t6=0;t6<=31;t6++) {
  for (t8=0;t8<=31;t8++) {
    for (t10=0;t10<=31;t10++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        R[t6][t8][t10][t17] = ((O[t6][t8][t10][t17] > 0.0f) ? O[t6][t8][t10][t17] : 0.0f);;
      }
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        bn_sum[t17] += R[t6][t8][t10][t17];;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_mean[t17] = (bn_sum[t17] * (1.0f / 32768));;
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_running_mean[t17] = (((1.0f - 0.1f) * bn_running_mean[t17]) + (0.1f * bn_mean[t17]));;
}
for (t6=0;t6<=31;t6++) {
  for (t8=0;t8<=31;t8++) {
    for (t10=0;t10<=31;t10++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        bn_sqsum[t17] += ((R[t6][t8][t10][t17] - bn_mean[t17]) * (R[t6][t8][t10][t17] - bn_mean[t17]));;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_var[t17] = (bn_sqsum[t17] * (1.0f / 32768));;
}
for (t6=0;t6<=31;t6++) {
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t17=lbv;t17<=ubv;t17++) {
    bn_invstd[t6][t17] = (1.0f / sqrtf(bn_var[t17] + 0.00001));;
  }
}
for (t6=0;t6<=31;t6++) {
  for (t8=0;t8<=31;t8++) {
    for (t10=0;t10<=31;t10++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        Xnorm[t6][t8][t10][t17] = ((R[t6][t8][t10][t17] - bn_mean[t17]) * bn_invstd[t6][t17]);;
      }
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        Y[t6][t8][t10][t17] = ((bn_gamma[t17] * Xnorm[t6][t8][t10][t17]) + bn_beta[t17]);;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_running_var[t17] = (((1.0f - 0.1f) * bn_running_var[t17]) + (0.1f * (bn_var[t17] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

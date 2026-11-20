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
  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26, orig_t27, orig_t28;
 register int orig_lbv, orig_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24, t25, t26, t27, t28;
 register int lbv, ubv;
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_sqsum[t3] = 0.0f;;
  bn_sum[t3] = 0.0f;;
}
for (t9=0;t9<=31;t9++) {
  for (t11=0;t11<=31;t11++) {
    for (t13=0;t13<=31;t13++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t15=lbv;t15<=ubv;t15++) {
        O[t9][t11][t13][t15] = bias[t11];;
      }
    }
  }
}
for (t15=0;t15<=31;t15++) {
  for (t17=0;t17<=31;t17++) {
    for (t19=0;t19<=31;t19++) {
      for (t21=0;t21<=31;t21++) {
        for (t23=2*t21;t23<=2*t21+2;t23++) {
          for (t25=2*t21+2*t23;t25<=2*t21+2*t23+2;t25++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t27=lbv;t27<=ubv;t27++) {
              O[t15][t17][t19][t27] += (I[t15][t21][t19 - 2 * t21 + t23][-2 * t21 - 2 * t23 + t25 + t27] * W[t17][t21][-2 * t21 + t23][-2 * t21 - 2 * t23 + t25]);;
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
      for (t11=lbv;t11<=ubv;t11++) {
        R[t6][t11][t8][t10] = ((O[t6][t11][t8][t10] > 0.0f) ? O[t6][t11][t8][t10] : 0.0f);;
        bn_sum[t11] += R[t6][t11][t8][t10];;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_mean[t3] = (bn_sum[t3] * (1.0f / 32768));;
  bn_running_mean[t3] = (((1.0f - 0.1f) * bn_running_mean[t3]) + (0.1f * bn_mean[t3]));;
}
for (t6=0;t6<=31;t6++) {
  for (t8=0;t8<=31;t8++) {
    for (t10=0;t10<=31;t10++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        bn_sqsum[t11] += ((R[t6][t11][t8][t10] - bn_mean[t11]) * (R[t6][t11][t8][t10] - bn_mean[t11]));;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_var[t3] = (bn_sqsum[t3] * (1.0f / 32768));;
}
for (t5=0;t5<=31;t5++) {
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t7=lbv;t7<=ubv;t7++) {
    bn_invstd[t5][t7] = (1.0f / sqrtf(bn_var[t7] + 0.00001));;
  }
}
for (t9=0;t9<=31;t9++) {
  for (t11=0;t11<=31;t11++) {
    for (t13=0;t13<=31;t13++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t15=lbv;t15<=ubv;t15++) {
        Xnorm[t9][t11][t13][t15] = ((R[t9][t11][t13][t15] - bn_mean[t11]) * bn_invstd[t9][t11]);;
        Y[t9][t11][t13][t15] = ((bn_gamma[t11] * Xnorm[t9][t11][t13][t15]) + bn_beta[t11]);;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_running_var[t3] = (((1.0f - 0.1f) * bn_running_var[t3]) + (0.1f * (bn_var[t3] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

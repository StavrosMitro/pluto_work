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

  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26, orig_t27, orig_t28;
 register int orig_lbv, orig_ubv;

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t6=lbv;t6<=ubv;t6++) {
  bn_sqsum[t6] = 0.0f;;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t6=lbv;t6<=ubv;t6++) {
  bn_sum[t6] = 0.0f;;
}
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=63;t7++) {
    for (t8=0;t8<=15;t8++) {
      for (t10=0;t10<=14;t10++) {
        O[t6][t7][t8][t10] = bias[t7];;
      }
      lbv=0;
      ubv=14;
#pragma ivdep
#pragma vector always
      for (t13=lbv;t13<=ubv;t13++) {
        O[t6][t7][t8][t13] += (I[t6][0][t8 - 2 * 0 + 0][-2 * 0 - 2 * 0 + 0 + t13] * W[t7][0][-2 * 0 + 0][-2 * 0 - 2 * 0 + 0]);;
      }
      O[t6][t7][t8][15] = bias[t7];;
      O[t6][t7][t8][15] += (I[t6][0][t8 - 2 * 0 + 0][-2 * 0 - 2 * 0 + 0 + 15] * W[t7][0][-2 * 0 + 0][-2 * 0 - 2 * 0 + 0]);;
      for (t12=1;t12<=2;t12++) {
        lbv=0;
        ubv=15;
#pragma ivdep
#pragma vector always
        for (t13=lbv;t13<=ubv;t13++) {
          O[t6][t7][t8][t13] += (I[t6][0][t8 - 2 * 0 + 0][-2 * 0 - 2 * 0 + t12 + t13] * W[t7][0][-2 * 0 + 0][-2 * 0 - 2 * 0 + t12]);;
        }
      }
      for (t11=1;t11<=2;t11++) {
        for (t12=2*t11;t12<=2*t11+2;t12++) {
          lbv=0;
          ubv=15;
#pragma ivdep
#pragma vector always
          for (t13=lbv;t13<=ubv;t13++) {
            O[t6][t7][t8][t13] += (I[t6][0][t8 - 2 * 0 + t11][-2 * 0 - 2 * t11 + t12 + t13] * W[t7][0][-2 * 0 + t11][-2 * 0 - 2 * t11 + t12]);;
          }
        }
      }
      for (t10=16;t10<=78;t10++) {
        for (t11=2*t10-30;t11<=2*t10-28;t11++) {
          for (t12=2*t10+2*t11-30;t12<=2*t10+2*t11-28;t12++) {
            lbv=0;
            ubv=15;
#pragma ivdep
#pragma vector always
            for (t13=lbv;t13<=ubv;t13++) {
              O[t6][t7][t8][t13] += (I[t6][(t10-15)][t8 - 2 * (t10-15) + t11][-2 * (t10-15) - 2 * t11 + t12 + t13] * W[t7][(t10-15)][-2 * (t10-15) + t11][-2 * (t10-15) - 2 * t11 + t12]);;
            }
          }
        }
      }
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        R[t6][t7][t8][t10] = ((O[t6][t7][t8][t10] > 0.0f) ? O[t6][t7][t8][t10] : 0.0f);;
      }
    }
  }
}
for (t6=0;t6<=63;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=15;t8++) {
      for (t10=0;t10<=15;t10++) {
        bn_sum[t6] += R[t7][t6][t8][t10];;
      }
    }
  }
  bn_mean[t6] = (bn_sum[t6] * (1.0f / 8192));;
  bn_running_mean[t6] = (((1.0f - 0.1f) * bn_running_mean[t6]) + (0.1f * bn_mean[t6]));;
}
for (t6=0;t6<=63;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=15;t8++) {
      for (t10=0;t10<=15;t10++) {
        bn_sqsum[t6] += ((R[t7][t6][t8][t10] - bn_mean[t6]) * (R[t7][t6][t8][t10] - bn_mean[t6]));;
      }
    }
  }
  bn_var[t6] = (bn_sqsum[t6] * (1.0f / 8192));;
  for (t7=31;t7<=62;t7++) {
    bn_invstd[(t7-31)][t6] = (1.0f / sqrtf(bn_var[t6] + 0.00001));;
    for (t8=15;t8<=30;t8++) {
      for (t10=15;t10<=30;t10++) {
        Xnorm[(t7-31)][t6][(t8-15)][(t10-15)] = ((R[(t7-31)][t6][(t8-15)][(t10-15)] - bn_mean[t6]) * bn_invstd[(t7-31)][t6]);;
        Y[(t7-31)][t6][(t8-15)][(t10-15)] = ((bn_gamma[t6] * Xnorm[(t7-31)][t6][(t8-15)][(t10-15)]) + bn_beta[t6]);;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t6=lbv;t6<=ubv;t6++) {
  bn_running_var[t6] = (((1.0f - 0.1f) * bn_running_var[t6]) + (0.1f * (bn_var[t6] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
}
}

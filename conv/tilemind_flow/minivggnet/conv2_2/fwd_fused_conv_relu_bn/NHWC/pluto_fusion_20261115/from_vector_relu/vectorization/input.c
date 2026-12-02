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
float I[32][18][18][64],W[3][3][64][64],bias[64],O[32][16][16][64],R[32][16][16][64];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][16][16][64],Y[32][16][16][64];
void forward_relu_bn(void) {
#pragma scop


  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26;
 register int orig_lbv, orig_ubv;

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=63;t1++) {
  bn_sqsum[t1] = 0.0f;;
  O[0][0][0][t1] = bias[t1];;
  for (t6=0;t6<=2;t6++) {
    for (t8=0;t8<=63;t8++) {
      O[0][0][0][t1] += (I[0][0 + 0][0 - 2 * 0 + t6][t8] * W[0][-2 * 0 + t6][t8][t1]);;
    }
  }
  for (t6=2;t6<=4;t6++) {
    for (t8=0;t8<=63;t8++) {
      O[0][0][0][t1] += (I[0][0 + 1][0 - 2 * 1 + t6][t8] * W[1][-2 * 1 + t6][t8][t1]);;
    }
  }
  bn_sum[t1] = 0.0f;;
  for (t6=4;t6<=6;t6++) {
    for (t8=0;t8<=63;t8++) {
      O[0][0][0][t1] += (I[0][0 + 2][0 - 2 * 2 + t6][t8] * W[2][-2 * 2 + t6][t8][t1]);;
    }
  }
  R[0][0][0][t1] = ((O[0][0][0][t1] > 0.0f) ? O[0][0][0][t1] : 0.0f);;
  bn_sum[t1] += R[0][0][0][t1];;
  for (t4=1;t4<=15;t4++) {
    O[0][0][t4][t1] = bias[t1];;
    for (t5=0;t5<=2;t5++) {
      for (t6=2*t5;t6<=2*t5+2;t6++) {
        for (t8=0;t8<=63;t8++) {
          O[0][0][t4][t1] += (I[0][0 + t5][t4 - 2 * t5 + t6][t8] * W[t5][-2 * t5 + t6][t8][t1]);;
        }
      }
    }
    R[0][0][t4][t1] = ((O[0][0][t4][t1] > 0.0f) ? O[0][0][t4][t1] : 0.0f);;
    bn_sum[t1] += R[0][0][t4][t1];;
  }
  for (t3=1;t3<=15;t3++) {
    for (t4=0;t4<=15;t4++) {
      O[0][t3][t4][t1] = bias[t1];;
      for (t5=0;t5<=2;t5++) {
        for (t6=2*t5;t6<=2*t5+2;t6++) {
          for (t8=0;t8<=63;t8++) {
            O[0][t3][t4][t1] += (I[0][t3 + t5][t4 - 2 * t5 + t6][t8] * W[t5][-2 * t5 + t6][t8][t1]);;
          }
        }
      }
      R[0][t3][t4][t1] = ((O[0][t3][t4][t1] > 0.0f) ? O[0][t3][t4][t1] : 0.0f);;
      bn_sum[t1] += R[0][t3][t4][t1];;
    }
  }
  for (t2=1;t2<=31;t2++) {
    for (t3=0;t3<=15;t3++) {
      for (t4=0;t4<=15;t4++) {
        O[t2][t3][t4][t1] = bias[t1];;
        for (t5=0;t5<=2;t5++) {
          for (t6=2*t5;t6<=2*t5+2;t6++) {
            for (t8=0;t8<=63;t8++) {
              O[t2][t3][t4][t1] += (I[t2][t3 + t5][t4 - 2 * t5 + t6][t8] * W[t5][-2 * t5 + t6][t8][t1]);;
            }
          }
        }
        R[t2][t3][t4][t1] = ((O[t2][t3][t4][t1] > 0.0f) ? O[t2][t3][t4][t1] : 0.0f);;
        bn_sum[t1] += R[t2][t3][t4][t1];;
      }
    }
  }
  bn_mean[t1] = (bn_sum[t1] * (1.0f / 8192));;
  bn_running_mean[t1] = (((1.0f - 0.1f) * bn_running_mean[t1]) + (0.1f * bn_mean[t1]));;
  for (t2=31;t2<=62;t2++) {
    for (t3=15;t3<=30;t3++) {
      for (t4=15;t4<=30;t4++) {
        bn_sqsum[t1] += ((R[(t2-31)][(t3-15)][(t4-15)][t1] - bn_mean[t1]) * (R[(t2-31)][(t3-15)][(t4-15)][t1] - bn_mean[t1]));;
      }
    }
  }
  bn_var[t1] = (bn_sqsum[t1] * (1.0f / 8192));;
  bn_invstd[0][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  Xnorm[0][0][0][t1] = ((R[0][0][0][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
  Y[0][0][0][t1] = ((bn_gamma[t1] * Xnorm[0][0][0][t1]) + bn_beta[t1]);;
  bn_running_var[t1] = (((1.0f - 0.1f) * bn_running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (t4=31;t4<=45;t4++) {
    Xnorm[0][0][(t4-30)][t1] = ((R[0][0][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
    Y[0][0][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[0][0][(t4-30)][t1]) + bn_beta[t1]);;
  }
  for (t3=31;t3<=45;t3++) {
    for (t4=30;t4<=45;t4++) {
      Xnorm[0][(t3-30)][(t4-30)][t1] = ((R[0][(t3-30)][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
      Y[0][(t3-30)][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[0][(t3-30)][(t4-30)][t1]) + bn_beta[t1]);;
    }
  }
  for (t2=63;t2<=93;t2++) {
    bn_invstd[(t2-62)][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
    for (t3=30;t3<=45;t3++) {
      for (t4=30;t4<=45;t4++) {
        Xnorm[(t2-62)][(t3-30)][(t4-30)][t1] = ((R[(t2-62)][(t3-30)][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[(t2-62)][t1]);;
        Y[(t2-62)][(t3-30)][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[(t2-62)][(t3-30)][(t4-30)][t1]) + bn_beta[t1]);;
      }
    }
  }
}

#pragma endscop
}

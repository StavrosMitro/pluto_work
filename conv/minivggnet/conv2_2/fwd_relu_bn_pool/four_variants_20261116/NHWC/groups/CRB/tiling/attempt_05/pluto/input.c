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
float P[32][8][8][64];
int PoolIdx[32][8][8][64];
void forward_relu_bn_pool(void) {
  int s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
 register int l0, u0;
#pragma scop



for (s1=0;s1<=63;s1++) {
  bn_sqsum[s1] = 0.0f;;
  O[0][0][0][s1] = bias[s1];;
  for (s6=0;s6<=2;s6++) {
    for (s8=0;s8<=63;s8++) {
      O[0][0][0][s1] += (I[0][0 + 0][0 + s6][s8] * W[0][s6][s8][s1]);;
    }
  }
  for (s6=2;s6<=4;s6++) {
    for (s8=0;s8<=63;s8++) {
      O[0][0][0][s1] += (I[0][0 + 1][0 + (s6-2)][s8] * W[1][(s6-2)][s8][s1]);;
    }
  }
  bn_sum[s1] = 0.0f;;
  for (s6=4;s6<=6;s6++) {
    for (s8=0;s8<=63;s8++) {
      O[0][0][0][s1] += (I[0][0 + 2][0 + (s6-4)][s8] * W[2][(s6-4)][s8][s1]);;
    }
  }
  R[0][0][0][s1] = ((O[0][0][0][s1] > 0.0f) ? O[0][0][0][s1] : 0.0f);;
  bn_sum[s1] += R[0][0][0][s1];;
  for (s4=1;s4<=15;s4++) {
    O[0][0][s4][s1] = bias[s1];;
    for (s5=0;s5<=2;s5++) {
      for (s6=2*s5;s6<=2*s5+2;s6++) {
        for (s8=0;s8<=63;s8++) {
          O[0][0][s4][s1] += (I[0][0 + s5][s4 + (-2*s5+s6)][s8] * W[s5][(-2*s5+s6)][s8][s1]);;
        }
      }
    }
    R[0][0][s4][s1] = ((O[0][0][s4][s1] > 0.0f) ? O[0][0][s4][s1] : 0.0f);;
    bn_sum[s1] += R[0][0][s4][s1];;
  }
  for (s3=1;s3<=15;s3++) {
    for (s4=0;s4<=15;s4++) {
      O[0][s3][s4][s1] = bias[s1];;
      for (s5=0;s5<=2;s5++) {
        for (s6=2*s5;s6<=2*s5+2;s6++) {
          for (s8=0;s8<=63;s8++) {
            O[0][s3][s4][s1] += (I[0][s3 + s5][s4 + (-2*s5+s6)][s8] * W[s5][(-2*s5+s6)][s8][s1]);;
          }
        }
      }
      R[0][s3][s4][s1] = ((O[0][s3][s4][s1] > 0.0f) ? O[0][s3][s4][s1] : 0.0f);;
      bn_sum[s1] += R[0][s3][s4][s1];;
    }
  }
  for (s2=1;s2<=31;s2++) {
    for (s3=0;s3<=15;s3++) {
      for (s4=0;s4<=15;s4++) {
        O[s2][s3][s4][s1] = bias[s1];;
        for (s5=0;s5<=2;s5++) {
          for (s6=2*s5;s6<=2*s5+2;s6++) {
            for (s8=0;s8<=63;s8++) {
              O[s2][s3][s4][s1] += (I[s2][s3 + s5][s4 + (-2*s5+s6)][s8] * W[s5][(-2*s5+s6)][s8][s1]);;
            }
          }
        }
        R[s2][s3][s4][s1] = ((O[s2][s3][s4][s1] > 0.0f) ? O[s2][s3][s4][s1] : 0.0f);;
        bn_sum[s1] += R[s2][s3][s4][s1];;
      }
    }
  }
  bn_mean[s1] = (bn_sum[s1] * (1.0f / 8192));;
  bn_running_mean[s1] = (((1.0f - 0.1f) * bn_running_mean[s1]) + (0.1f * bn_mean[s1]));;
  for (s2=31;s2<=62;s2++) {
    for (s3=15;s3<=30;s3++) {
      for (s4=15;s4<=30;s4++) {
        bn_sqsum[s1] += ((R[(s2-31)][(s3-15)][(s4-15)][s1] - bn_mean[s1]) * (R[(s2-31)][(s3-15)][(s4-15)][s1] - bn_mean[s1]));;
      }
    }
  }
  bn_var[s1] = (bn_sqsum[s1] * (1.0f / 8192));;
  bn_invstd[0][s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
  Xnorm[0][0][0][s1] = ((R[0][0][0][s1] - bn_mean[s1]) * bn_invstd[0][s1]);;
  Y[0][0][0][s1] = ((bn_gamma[s1] * Xnorm[0][0][0][s1]) + bn_beta[s1]);;
  bn_running_var[s1] = (((1.0f - 0.1f) * bn_running_var[s1]) + (0.1f * (bn_var[s1] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (s4=31;s4<=45;s4++) {
    Xnorm[0][0][(s4-30)][s1] = ((R[0][0][(s4-30)][s1] - bn_mean[s1]) * bn_invstd[0][s1]);;
    Y[0][0][(s4-30)][s1] = ((bn_gamma[s1] * Xnorm[0][0][(s4-30)][s1]) + bn_beta[s1]);;
  }
  for (s3=31;s3<=45;s3++) {
    for (s4=30;s4<=45;s4++) {
      Xnorm[0][(s3-30)][(s4-30)][s1] = ((R[0][(s3-30)][(s4-30)][s1] - bn_mean[s1]) * bn_invstd[0][s1]);;
      Y[0][(s3-30)][(s4-30)][s1] = ((bn_gamma[s1] * Xnorm[0][(s3-30)][(s4-30)][s1]) + bn_beta[s1]);;
    }
  }
  for (s2=63;s2<=93;s2++) {
    bn_invstd[(s2-62)][s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
    for (s3=30;s3<=45;s3++) {
      for (s4=30;s4<=45;s4++) {
        Xnorm[(s2-62)][(s3-30)][(s4-30)][s1] = ((R[(s2-62)][(s3-30)][(s4-30)][s1] - bn_mean[s1]) * bn_invstd[(s2-62)][s1]);;
        Y[(s2-62)][(s3-30)][(s4-30)][s1] = ((bn_gamma[s1] * Xnorm[(s2-62)][(s3-30)][(s4-30)][s1]) + bn_beta[s1]);;
      }
    }
  }
}

#pragma endscop
}

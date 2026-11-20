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
  int s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, s12, s13;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  bn_sqsum[t2] = 0.0f;;
  O[0][0][0][t2] = bias[t2];;
  for (t4=0;t4<=2;t4++) {
    for (t6=0;t6<=63;t6++) {
      O[0][0][0][t2] += (I[0][0][t4][t6] * W[0][t4][t6][t2]);;
    }
  }
  for (t4=2;t4<=4;t4++) {
    for (t6=0;t6<=63;t6++) {
      O[0][0][0][t2] += (I[0][1][t4 - 2][t6] * W[1][t4 - 2][t6][t2]);;
    }
  }
  bn_sum[t2] = 0.0f;;
  for (t4=4;t4<=6;t4++) {
    for (t6=0;t6<=63;t6++) {
      O[0][0][0][t2] += (I[0][2][t4 - 4][t6] * W[2][t4 - 4][t6][t2]);;
    }
  }
  R[0][0][0][t2] = ((O[0][0][0][t2] > 0.0f) ? O[0][0][0][t2] : 0.0f);;
  bn_sum[t2] += R[0][0][0][t2];;
  for (t4=1;t4<=15;t4++) {
    O[0][0][t4][t2] = bias[t2];;
    for (t6=0;t6<=2;t6++) {
      for (t8=2*t6;t8<=2*t6+2;t8++) {
        for (t10=0;t10<=63;t10++) {
          O[0][0][t4][t2] += (I[0][t6][t4 - 2 * t6 + t8][t10] * W[t6][-2 * t6 + t8][t10][t2]);;
        }
      }
    }
    R[0][0][t4][t2] = ((O[0][0][t4][t2] > 0.0f) ? O[0][0][t4][t2] : 0.0f);;
    bn_sum[t2] += R[0][0][t4][t2];;
  }
  for (t4=1;t4<=15;t4++) {
    for (t6=0;t6<=15;t6++) {
      O[0][t4][t6][t2] = bias[t2];;
      for (t8=0;t8<=2;t8++) {
        for (t10=2*t8;t10<=2*t8+2;t10++) {
          for (t12=0;t12<=63;t12++) {
            O[0][t4][t6][t2] += (I[0][t4 + t8][t6 - 2 * t8 + t10][t12] * W[t8][-2 * t8 + t10][t12][t2]);;
          }
        }
      }
      R[0][t4][t6][t2] = ((O[0][t4][t6][t2] > 0.0f) ? O[0][t4][t6][t2] : 0.0f);;
      bn_sum[t2] += R[0][t4][t6][t2];;
    }
  }
  for (t4=1;t4<=31;t4++) {
    for (t6=0;t6<=15;t6++) {
      for (t8=0;t8<=15;t8++) {
        O[t4][t6][t8][t2] = bias[t2];;
        for (t10=0;t10<=2;t10++) {
          for (t12=2*t10;t12<=2*t10+2;t12++) {
            for (t14=0;t14<=63;t14++) {
              O[t4][t6][t8][t2] += (I[t4][t6 + t10][t8 - 2 * t10 + t12][t14] * W[t10][-2 * t10 + t12][t14][t2]);;
            }
          }
        }
        R[t4][t6][t8][t2] = ((O[t4][t6][t8][t2] > 0.0f) ? O[t4][t6][t8][t2] : 0.0f);;
        bn_sum[t2] += R[t4][t6][t8][t2];;
      }
    }
  }
  bn_mean[t2] = (bn_sum[t2] * (1.0f / 8192));;
  bn_running_mean[t2] = (((1.0f - 0.1f) * bn_running_mean[t2]) + (0.1f * bn_mean[t2]));;
  for (t4=31;t4<=62;t4++) {
    for (t6=15;t6<=30;t6++) {
      for (t8=15;t8<=30;t8++) {
        bn_sqsum[t2] += ((R[t4 - 31][t6 - 15][t8 - 15][t2] - bn_mean[t2]) * (R[t4 - 31][t6 - 15][t8 - 15][t2] - bn_mean[t2]));;
      }
    }
  }
  bn_var[t2] = (bn_sqsum[t2] * (1.0f / 8192));;
  bn_invstd[0][t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
  Xnorm[0][0][0][t2] = ((R[0][0][0][t2] - bn_mean[t2]) * bn_invstd[0][t2]);;
  Y[0][0][0][t2] = ((bn_gamma[t2] * Xnorm[0][0][0][t2]) + bn_beta[t2]);;
  bn_running_var[t2] = (((1.0f - 0.1f) * bn_running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (t4=31;t4<=45;t4++) {
    Xnorm[0][0][t4 - 30][t2] = ((R[0][0][t4 - 30][t2] - bn_mean[t2]) * bn_invstd[0][t2]);;
    Y[0][0][t4 - 30][t2] = ((bn_gamma[t2] * Xnorm[0][0][t4 - 30][t2]) + bn_beta[t2]);;
  }
  for (t4=31;t4<=37;t4++) {
    for (t6=30;t6<=45;t6++) {
      Xnorm[0][t4 - 30][t6 - 30][t2] = ((R[0][t4 - 30][t6 - 30][t2] - bn_mean[t2]) * bn_invstd[0][t2]);;
      Y[0][t4 - 30][t6 - 30][t2] = ((bn_gamma[t2] * Xnorm[0][t4 - 30][t6 - 30][t2]) + bn_beta[t2]);;
    }
  }
  for (t4=38;t4<=45;t4++) {
    for (t6=30;t6<=37;t6++) {
      Xnorm[0][t4 - 30][t6 - 30][t2] = ((R[0][t4 - 30][t6 - 30][t2] - bn_mean[t2]) * bn_invstd[0][t2]);;
      Y[0][t4 - 30][t6 - 30][t2] = ((bn_gamma[t2] * Xnorm[0][t4 - 30][t6 - 30][t2]) + bn_beta[t2]);;
    }
    for (t6=38;t6<=45;t6++) {
      Xnorm[0][t4 - 30][t6 - 30][t2] = ((R[0][t4 - 30][t6 - 30][t2] - bn_mean[t2]) * bn_invstd[0][t2]);;
      Y[0][t4 - 30][t6 - 30][t2] = ((bn_gamma[t2] * Xnorm[0][t4 - 30][t6 - 30][t2]) + bn_beta[t2]);;
      PoolIdx[0][t4 - 38][t6 - 38][t2] = ((((Y[0][2 * t4 - 76][2 * t6 - 76][t2] >= Y[0][2 * t4 - 75][2 * t6 - 76][t2]) && (Y[0][2 * t4 - 76][2 * t6 - 76][t2] >= Y[0][2 * t4 - 76][2 * t6 - 75][t2])) && (Y[0][2 * t4 - 76][2 * t6 - 76][t2] >= Y[0][2 * t4 - 75][2 * t6 - 75][t2])) ? 0 : (((Y[0][2 * t4 - 75][2 * t6 - 76][t2] >= Y[0][2 * t4 - 76][2 * t6 - 75][t2]) && (Y[0][2 * t4 - 75][2 * t6 - 76][t2] >= Y[0][2 * t4 - 75][2 * t6 - 75][t2])) ? 2 : ((Y[0][2 * t4 - 76][2 * t6 - 75][t2] >= Y[0][2 * t4 - 75][2 * t6 - 75][t2]) ? 1 : 3)));;
      P[0][t4 - 38][t6 - 38][t2] = ((((Y[0][2 * t4 - 76][2 * t6 - 76][t2] >= Y[0][2 * t4 - 75][2 * t6 - 76][t2]) ? Y[0][2 * t4 - 76][2 * t6 - 76][t2] : Y[0][2 * t4 - 75][2 * t6 - 76][t2]) >= ((Y[0][2 * t4 - 76][2 * t6 - 75][t2] >= Y[0][2 * t4 - 75][2 * t6 - 75][t2]) ? Y[0][2 * t4 - 76][2 * t6 - 75][t2] : Y[0][2 * t4 - 75][2 * t6 - 75][t2])) ? ((Y[0][2 * t4 - 76][2 * t6 - 76][t2] >= Y[0][2 * t4 - 75][2 * t6 - 76][t2]) ? Y[0][2 * t4 - 76][2 * t6 - 76][t2] : Y[0][2 * t4 - 75][2 * t6 - 76][t2]) : ((Y[0][2 * t4 - 76][2 * t6 - 75][t2] >= Y[0][2 * t4 - 75][2 * t6 - 75][t2]) ? Y[0][2 * t4 - 76][2 * t6 - 75][t2] : Y[0][2 * t4 - 75][2 * t6 - 75][t2]));;
    }
  }
  for (t4=63;t4<=93;t4++) {
    bn_invstd[t4 - 62][t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
    for (t6=30;t6<=37;t6++) {
      for (t8=30;t8<=45;t8++) {
        Xnorm[t4 - 62][t6 - 30][t8 - 30][t2] = ((R[t4 - 62][t6 - 30][t8 - 30][t2] - bn_mean[t2]) * bn_invstd[t4 - 62][t2]);;
        Y[t4 - 62][t6 - 30][t8 - 30][t2] = ((bn_gamma[t2] * Xnorm[t4 - 62][t6 - 30][t8 - 30][t2]) + bn_beta[t2]);;
      }
    }
    for (t6=38;t6<=45;t6++) {
      for (t8=30;t8<=37;t8++) {
        Xnorm[t4 - 62][t6 - 30][t8 - 30][t2] = ((R[t4 - 62][t6 - 30][t8 - 30][t2] - bn_mean[t2]) * bn_invstd[t4 - 62][t2]);;
        Y[t4 - 62][t6 - 30][t8 - 30][t2] = ((bn_gamma[t2] * Xnorm[t4 - 62][t6 - 30][t8 - 30][t2]) + bn_beta[t2]);;
      }
      for (t8=38;t8<=45;t8++) {
        Xnorm[t4 - 62][t6 - 30][t8 - 30][t2] = ((R[t4 - 62][t6 - 30][t8 - 30][t2] - bn_mean[t2]) * bn_invstd[t4 - 62][t2]);;
        Y[t4 - 62][t6 - 30][t8 - 30][t2] = ((bn_gamma[t2] * Xnorm[t4 - 62][t6 - 30][t8 - 30][t2]) + bn_beta[t2]);;
        PoolIdx[t4 - 62][t6 - 38][t8 - 38][t2] = ((((Y[t4 - 62][2 * t6 - 76][2 * t8 - 76][t2] >= Y[t4 - 62][2 * t6 - 75][2 * t8 - 76][t2]) && (Y[t4 - 62][2 * t6 - 76][2 * t8 - 76][t2] >= Y[t4 - 62][2 * t6 - 76][2 * t8 - 75][t2])) && (Y[t4 - 62][2 * t6 - 76][2 * t8 - 76][t2] >= Y[t4 - 62][2 * t6 - 75][2 * t8 - 75][t2])) ? 0 : (((Y[t4 - 62][2 * t6 - 75][2 * t8 - 76][t2] >= Y[t4 - 62][2 * t6 - 76][2 * t8 - 75][t2]) && (Y[t4 - 62][2 * t6 - 75][2 * t8 - 76][t2] >= Y[t4 - 62][2 * t6 - 75][2 * t8 - 75][t2])) ? 2 : ((Y[t4 - 62][2 * t6 - 76][2 * t8 - 75][t2] >= Y[t4 - 62][2 * t6 - 75][2 * t8 - 75][t2]) ? 1 : 3)));;
        P[t4 - 62][t6 - 38][t8 - 38][t2] = ((((Y[t4 - 62][2 * t6 - 76][2 * t8 - 76][t2] >= Y[t4 - 62][2 * t6 - 75][2 * t8 - 76][t2]) ? Y[t4 - 62][2 * t6 - 76][2 * t8 - 76][t2] : Y[t4 - 62][2 * t6 - 75][2 * t8 - 76][t2]) >= ((Y[t4 - 62][2 * t6 - 76][2 * t8 - 75][t2] >= Y[t4 - 62][2 * t6 - 75][2 * t8 - 75][t2]) ? Y[t4 - 62][2 * t6 - 76][2 * t8 - 75][t2] : Y[t4 - 62][2 * t6 - 75][2 * t8 - 75][t2])) ? ((Y[t4 - 62][2 * t6 - 76][2 * t8 - 76][t2] >= Y[t4 - 62][2 * t6 - 75][2 * t8 - 76][t2]) ? Y[t4 - 62][2 * t6 - 76][2 * t8 - 76][t2] : Y[t4 - 62][2 * t6 - 75][2 * t8 - 76][t2]) : ((Y[t4 - 62][2 * t6 - 76][2 * t8 - 75][t2] >= Y[t4 - 62][2 * t6 - 75][2 * t8 - 75][t2]) ? Y[t4 - 62][2 * t6 - 76][2 * t8 - 75][t2] : Y[t4 - 62][2 * t6 - 75][2 * t8 - 75][t2]));;
      }
    }
  }
}
}

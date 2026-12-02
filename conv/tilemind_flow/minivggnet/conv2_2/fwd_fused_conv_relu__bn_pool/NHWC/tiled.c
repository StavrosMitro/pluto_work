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
/* CR */
{

  int s1, s2, s3, s4, s5, s6, s7, s8;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24, t25, t26;
 register int lbv, ubv;
for (t2=0;t2<=7;t2++) {
  for (t13=4*t2;t13<=4*t2+3;t13++) {
    for (t15=0;t15<=15;t15++) {
      for (t17=0;t17<=15;t17++) {
        for (t19=0;t19<=63;t19++) {
          O[t13][t15][t17][t19] = bias[t19];;
        }
      }
    }
  }
  for (t13=4*t2;t13<=4*t2+3;t13++) {
    for (t15=0;t15<=15;t15++) {
      for (t17=0;t17<=15;t17++) {
        for (t19=0;t19<=63;t19++) {
          for (t21=0;t21<=2;t21++) {
            for (t23=2*t21;t23<=2*t21+2;t23++) {
              for (t25=0;t25<=63;t25++) {
                O[t13][t15][t17][t19] += (I[t13][t15 + t21][t17 - 2 * t21 + t23][t25] * W[t21][-2 * t21 + t23][t25][t19]);;
              }
            }
          }
        }
      }
    }
  }
  for (t13=4*t2;t13<=4*t2+3;t13++) {
    for (t15=0;t15<=15;t15++) {
      for (t17=0;t17<=15;t17++) {
        for (t19=0;t19<=63;t19++) {
          R[t13][t15][t17][t19] = ((O[t13][t15][t17][t19] > 0.0f) ? O[t13][t15][t17][t19] : 0.0f);;
        }
      }
    }
  }
}

}
/* BP */
{

  int s1, s2, s3, s4, s5, s6, s7, s8, s9;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=15;t2++) {
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_sqsum[t5] = 0.0f;;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_sum[t5] = 0.0f;;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=0;t7<=31;t7++) {
      for (t9=0;t9<=15;t9++) {
        for (t11=0;t11<=15;t11++) {
          bn_sum[t5] += R[t7][t9][t11][t5];;
        }
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_mean[t5] = (bn_sum[t5] * (1.0f / 8192));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_running_mean[t5] = (((1.0f - 0.1f) * bn_running_mean[t5]) + (0.1f * bn_mean[t5]));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=31;t7<=62;t7++) {
      for (t9=15;t9<=30;t9++) {
        for (t11=15;t11<=30;t11++) {
          bn_sqsum[t5] += ((R[t7 - 31][t9 - 15][t11 - 15][t5] - bn_mean[t5]) * (R[t7 - 31][t9 - 15][t11 - 15][t5] - bn_mean[t5]));;
        }
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_var[t5] = (bn_sqsum[t5] * (1.0f / 8192));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_invstd[0][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    Xnorm[0][0][0][t5] = ((R[0][0][0][t5] - bn_mean[t5]) * bn_invstd[0][t5]);;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    Y[0][0][0][t5] = ((bn_gamma[t5] * Xnorm[0][0][0][t5]) + bn_beta[t5]);;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_running_var[t5] = (((1.0f - 0.1f) * bn_running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=31;t7<=45;t7++) {
      Xnorm[0][0][t7 - 30][t5] = ((R[0][0][t7 - 30][t5] - bn_mean[t5]) * bn_invstd[0][t5]);;
      Y[0][0][t7 - 30][t5] = ((bn_gamma[t5] * Xnorm[0][0][t7 - 30][t5]) + bn_beta[t5]);;
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=31;t7<=37;t7++) {
      for (t9=30;t9<=45;t9++) {
        Xnorm[0][t7 - 30][t9 - 30][t5] = ((R[0][t7 - 30][t9 - 30][t5] - bn_mean[t5]) * bn_invstd[0][t5]);;
        Y[0][t7 - 30][t9 - 30][t5] = ((bn_gamma[t5] * Xnorm[0][t7 - 30][t9 - 30][t5]) + bn_beta[t5]);;
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=38;t7<=45;t7++) {
      for (t9=30;t9<=37;t9++) {
        Xnorm[0][t7 - 30][t9 - 30][t5] = ((R[0][t7 - 30][t9 - 30][t5] - bn_mean[t5]) * bn_invstd[0][t5]);;
        Y[0][t7 - 30][t9 - 30][t5] = ((bn_gamma[t5] * Xnorm[0][t7 - 30][t9 - 30][t5]) + bn_beta[t5]);;
      }
      for (t9=38;t9<=45;t9++) {
        Xnorm[0][t7 - 30][t9 - 30][t5] = ((R[0][t7 - 30][t9 - 30][t5] - bn_mean[t5]) * bn_invstd[0][t5]);;
        Y[0][t7 - 30][t9 - 30][t5] = ((bn_gamma[t5] * Xnorm[0][t7 - 30][t9 - 30][t5]) + bn_beta[t5]);;
        PoolIdx[0][t7 - 38][t9 - 38][t5] = ((((Y[0][2 * t7 - 76][2 * t9 - 76][t5] >= Y[0][2 * t7 - 75][2 * t9 - 76][t5]) && (Y[0][2 * t7 - 76][2 * t9 - 76][t5] >= Y[0][2 * t7 - 76][2 * t9 - 75][t5])) && (Y[0][2 * t7 - 76][2 * t9 - 76][t5] >= Y[0][2 * t7 - 75][2 * t9 - 75][t5])) ? 0 : (((Y[0][2 * t7 - 75][2 * t9 - 76][t5] >= Y[0][2 * t7 - 76][2 * t9 - 75][t5]) && (Y[0][2 * t7 - 75][2 * t9 - 76][t5] >= Y[0][2 * t7 - 75][2 * t9 - 75][t5])) ? 2 : ((Y[0][2 * t7 - 76][2 * t9 - 75][t5] >= Y[0][2 * t7 - 75][2 * t9 - 75][t5]) ? 1 : 3)));;
        P[0][t7 - 38][t9 - 38][t5] = ((((Y[0][2 * t7 - 76][2 * t9 - 76][t5] >= Y[0][2 * t7 - 75][2 * t9 - 76][t5]) ? Y[0][2 * t7 - 76][2 * t9 - 76][t5] : Y[0][2 * t7 - 75][2 * t9 - 76][t5]) >= ((Y[0][2 * t7 - 76][2 * t9 - 75][t5] >= Y[0][2 * t7 - 75][2 * t9 - 75][t5]) ? Y[0][2 * t7 - 76][2 * t9 - 75][t5] : Y[0][2 * t7 - 75][2 * t9 - 75][t5])) ? ((Y[0][2 * t7 - 76][2 * t9 - 76][t5] >= Y[0][2 * t7 - 75][2 * t9 - 76][t5]) ? Y[0][2 * t7 - 76][2 * t9 - 76][t5] : Y[0][2 * t7 - 75][2 * t9 - 76][t5]) : ((Y[0][2 * t7 - 76][2 * t9 - 75][t5] >= Y[0][2 * t7 - 75][2 * t9 - 75][t5]) ? Y[0][2 * t7 - 76][2 * t9 - 75][t5] : Y[0][2 * t7 - 75][2 * t9 - 75][t5]));;
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=63;t7<=93;t7++) {
      bn_invstd[t7 - 62][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
      for (t9=30;t9<=37;t9++) {
        for (t11=30;t11<=45;t11++) {
          Xnorm[t7 - 62][t9 - 30][t11 - 30][t5] = ((R[t7 - 62][t9 - 30][t11 - 30][t5] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
          Y[t7 - 62][t9 - 30][t11 - 30][t5] = ((bn_gamma[t5] * Xnorm[t7 - 62][t9 - 30][t11 - 30][t5]) + bn_beta[t5]);;
        }
      }
      for (t9=38;t9<=45;t9++) {
        for (t11=30;t11<=37;t11++) {
          Xnorm[t7 - 62][t9 - 30][t11 - 30][t5] = ((R[t7 - 62][t9 - 30][t11 - 30][t5] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
          Y[t7 - 62][t9 - 30][t11 - 30][t5] = ((bn_gamma[t5] * Xnorm[t7 - 62][t9 - 30][t11 - 30][t5]) + bn_beta[t5]);;
        }
        for (t11=38;t11<=45;t11++) {
          Xnorm[t7 - 62][t9 - 30][t11 - 30][t5] = ((R[t7 - 62][t9 - 30][t11 - 30][t5] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
          Y[t7 - 62][t9 - 30][t11 - 30][t5] = ((bn_gamma[t5] * Xnorm[t7 - 62][t9 - 30][t11 - 30][t5]) + bn_beta[t5]);;
          PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5] = ((((Y[t7 - 62][2 * t9 - 76][2 * t11 - 76][t5] >= Y[t7 - 62][2 * t9 - 75][2 * t11 - 76][t5]) && (Y[t7 - 62][2 * t9 - 76][2 * t11 - 76][t5] >= Y[t7 - 62][2 * t9 - 76][2 * t11 - 75][t5])) && (Y[t7 - 62][2 * t9 - 76][2 * t11 - 76][t5] >= Y[t7 - 62][2 * t9 - 75][2 * t11 - 75][t5])) ? 0 : (((Y[t7 - 62][2 * t9 - 75][2 * t11 - 76][t5] >= Y[t7 - 62][2 * t9 - 76][2 * t11 - 75][t5]) && (Y[t7 - 62][2 * t9 - 75][2 * t11 - 76][t5] >= Y[t7 - 62][2 * t9 - 75][2 * t11 - 75][t5])) ? 2 : ((Y[t7 - 62][2 * t9 - 76][2 * t11 - 75][t5] >= Y[t7 - 62][2 * t9 - 75][2 * t11 - 75][t5]) ? 1 : 3)));;
          P[t7 - 62][t9 - 38][t11 - 38][t5] = ((((Y[t7 - 62][2 * t9 - 76][2 * t11 - 76][t5] >= Y[t7 - 62][2 * t9 - 75][2 * t11 - 76][t5]) ? Y[t7 - 62][2 * t9 - 76][2 * t11 - 76][t5] : Y[t7 - 62][2 * t9 - 75][2 * t11 - 76][t5]) >= ((Y[t7 - 62][2 * t9 - 76][2 * t11 - 75][t5] >= Y[t7 - 62][2 * t9 - 75][2 * t11 - 75][t5]) ? Y[t7 - 62][2 * t9 - 76][2 * t11 - 75][t5] : Y[t7 - 62][2 * t9 - 75][2 * t11 - 75][t5])) ? ((Y[t7 - 62][2 * t9 - 76][2 * t11 - 76][t5] >= Y[t7 - 62][2 * t9 - 75][2 * t11 - 76][t5]) ? Y[t7 - 62][2 * t9 - 76][2 * t11 - 76][t5] : Y[t7 - 62][2 * t9 - 75][2 * t11 - 76][t5]) : ((Y[t7 - 62][2 * t9 - 76][2 * t11 - 75][t5] >= Y[t7 - 62][2 * t9 - 75][2 * t11 - 75][t5]) ? Y[t7 - 62][2 * t9 - 76][2 * t11 - 75][t5] : Y[t7 - 62][2 * t9 - 75][2 * t11 - 75][t5]));;
        }
      }
    }
  }
}

}
}

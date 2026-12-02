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
/* CRB */
{

  int s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    bn_sqsum[t5] = 0.0f;;
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    O[0][0][0][t5] = bias[t5];;
  }
  for (t4=0;t4<=1;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=2*t4;t7<=min(2,2*t4+1);t7++) {
        for (t9=0;t9<=63;t9++) {
          O[0][0][0][t5] += (I[0][0][t7][t9] * W[0][t7][t9][t5]);;
        }
      }
    }
  }
  for (t4=1;t4<=2;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=2*t4;t7<=min(4,2*t4+1);t7++) {
        for (t9=0;t9<=63;t9++) {
          O[0][0][0][t5] += (I[0][1][t7 - 2][t9] * W[1][t7 - 2][t9][t5]);;
        }
      }
    }
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    bn_sum[t5] = 0.0f;;
  }
  for (t4=2;t4<=3;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=2*t4;t7<=min(6,2*t4+1);t7++) {
        for (t9=0;t9<=63;t9++) {
          O[0][0][0][t5] += (I[0][2][t7 - 4][t9] * W[2][t7 - 4][t9][t5]);;
        }
      }
    }
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    R[0][0][0][t5] = ((O[0][0][0][t5] > 0.0f) ? O[0][0][0][t5] : 0.0f);;
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    bn_sum[t5] += R[0][0][0][t5];;
  }
  for (t4=0;t4<=7;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=max(1,2*t4);t7<=2*t4+1;t7++) {
        O[0][0][t7][t5] = bias[t5];;
        for (t9=0;t9<=2;t9++) {
          for (t11=2*t9;t11<=2*t9+2;t11++) {
            for (t13=0;t13<=63;t13++) {
              O[0][0][t7][t5] += (I[0][t9][t7 - 2 * t9 + t11][t13] * W[t9][-2 * t9 + t11][t13][t5]);;
            }
          }
        }
        R[0][0][t7][t5] = ((O[0][0][t7][t5] > 0.0f) ? O[0][0][t7][t5] : 0.0f);;
        bn_sum[t5] += R[0][0][t7][t5];;
      }
    }
  }
  for (t4=0;t4<=7;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=max(1,2*t4);t7<=2*t4+1;t7++) {
        for (t9=0;t9<=15;t9++) {
          O[0][t7][t9][t5] = bias[t5];;
          for (t11=0;t11<=2;t11++) {
            for (t13=2*t11;t13<=2*t11+2;t13++) {
              for (t15=0;t15<=63;t15++) {
                O[0][t7][t9][t5] += (I[0][t7 + t11][t9 - 2 * t11 + t13][t15] * W[t11][-2 * t11 + t13][t15][t5]);;
              }
            }
          }
          R[0][t7][t9][t5] = ((O[0][t7][t9][t5] > 0.0f) ? O[0][t7][t9][t5] : 0.0f);;
          bn_sum[t5] += R[0][t7][t9][t5];;
        }
      }
    }
  }
  for (t4=0;t4<=15;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=max(1,2*t4);t7<=2*t4+1;t7++) {
        for (t9=0;t9<=15;t9++) {
          for (t11=0;t11<=15;t11++) {
            O[t7][t9][t11][t5] = bias[t5];;
            for (t13=0;t13<=2;t13++) {
              for (t15=2*t13;t15<=2*t13+2;t15++) {
                for (t17=0;t17<=63;t17++) {
                  O[t7][t9][t11][t5] += (I[t7][t9 + t13][t11 - 2 * t13 + t15][t17] * W[t13][-2 * t13 + t15][t17][t5]);;
                }
              }
            }
            R[t7][t9][t11][t5] = ((O[t7][t9][t11][t5] > 0.0f) ? O[t7][t9][t11][t5] : 0.0f);;
            bn_sum[t5] += R[t7][t9][t11][t5];;
          }
        }
      }
    }
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    bn_mean[t5] = (bn_sum[t5] * (1.0f / 8192));;
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    bn_running_mean[t5] = (((1.0f - 0.1f) * bn_running_mean[t5]) + (0.1f * bn_mean[t5]));;
  }
  for (t4=15;t4<=31;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=max(31,2*t4);t7<=min(62,2*t4+1);t7++) {
        for (t9=15;t9<=30;t9++) {
          for (t11=15;t11<=30;t11++) {
            bn_sqsum[t5] += ((R[t7 - 31][t9 - 15][t11 - 15][t5] - bn_mean[t5]) * (R[t7 - 31][t9 - 15][t11 - 15][t5] - bn_mean[t5]));;
          }
        }
      }
    }
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    bn_var[t5] = (bn_sqsum[t5] * (1.0f / 8192));;
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    bn_invstd[0][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    Xnorm[0][0][0][t5] = ((R[0][0][0][t5] - bn_mean[t5]) * bn_invstd[0][t5]);;
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    Y[0][0][0][t5] = ((bn_gamma[t5] * Xnorm[0][0][0][t5]) + bn_beta[t5]);;
  }
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    bn_running_var[t5] = (((1.0f - 0.1f) * bn_running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  }
  for (t4=15;t4<=22;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=max(31,2*t4);t7<=2*t4+1;t7++) {
        Xnorm[0][0][t7 - 30][t5] = ((R[0][0][t7 - 30][t5] - bn_mean[t5]) * bn_invstd[0][t5]);;
        Y[0][0][t7 - 30][t5] = ((bn_gamma[t5] * Xnorm[0][0][t7 - 30][t5]) + bn_beta[t5]);;
      }
    }
  }
  for (t4=15;t4<=22;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=max(31,2*t4);t7<=2*t4+1;t7++) {
        for (t9=30;t9<=45;t9++) {
          Xnorm[0][t7 - 30][t9 - 30][t5] = ((R[0][t7 - 30][t9 - 30][t5] - bn_mean[t5]) * bn_invstd[0][t5]);;
          Y[0][t7 - 30][t9 - 30][t5] = ((bn_gamma[t5] * Xnorm[0][t7 - 30][t9 - 30][t5]) + bn_beta[t5]);;
        }
      }
    }
  }
  for (t4=31;t4<=46;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t7=max(63,2*t4);t7<=2*t4+1;t7++) {
        bn_invstd[t7 - 62][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
        for (t9=30;t9<=45;t9++) {
          for (t11=30;t11<=45;t11++) {
            Xnorm[t7 - 62][t9 - 30][t11 - 30][t5] = ((R[t7 - 62][t9 - 30][t11 - 30][t5] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
            Y[t7 - 62][t9 - 30][t11 - 30][t5] = ((bn_gamma[t5] * Xnorm[t7 - 62][t9 - 30][t11 - 30][t5]) + bn_beta[t5]);;
          }
        }
      }
    }
  }
}

}
/* P */
{

  int s1, s2, s3, s4;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
 register int lbv, ubv;
for (t4=0;t4<=1;t4++) {
  for (t9=0;t9<=31;t9++) {
    for (t11=4*t4;t11<=4*t4+3;t11++) {
      for (t13=0;t13<=7;t13++) {
        for (t15=0;t15<=63;t15++) {
          P[t9][t11][t13][t15] = ((((Y[t9][2 * t11][2 * t13][t15] >= Y[t9][2 * t11 + 1][2 * t13][t15]) ? Y[t9][2 * t11][2 * t13][t15] : Y[t9][2 * t11 + 1][2 * t13][t15]) >= ((Y[t9][2 * t11][2 * t13 + 1][t15] >= Y[t9][2 * t11 + 1][2 * t13 + 1][t15]) ? Y[t9][2 * t11][2 * t13 + 1][t15] : Y[t9][2 * t11 + 1][2 * t13 + 1][t15])) ? ((Y[t9][2 * t11][2 * t13][t15] >= Y[t9][2 * t11 + 1][2 * t13][t15]) ? Y[t9][2 * t11][2 * t13][t15] : Y[t9][2 * t11 + 1][2 * t13][t15]) : ((Y[t9][2 * t11][2 * t13 + 1][t15] >= Y[t9][2 * t11 + 1][2 * t13 + 1][t15]) ? Y[t9][2 * t11][2 * t13 + 1][t15] : Y[t9][2 * t11 + 1][2 * t13 + 1][t15]));;
          PoolIdx[t9][t11][t13][t15] = ((((Y[t9][2 * t11][2 * t13][t15] >= Y[t9][2 * t11 + 1][2 * t13][t15]) && (Y[t9][2 * t11][2 * t13][t15] >= Y[t9][2 * t11][2 * t13 + 1][t15])) && (Y[t9][2 * t11][2 * t13][t15] >= Y[t9][2 * t11 + 1][2 * t13 + 1][t15])) ? 0 : (((Y[t9][2 * t11 + 1][2 * t13][t15] >= Y[t9][2 * t11][2 * t13 + 1][t15]) && (Y[t9][2 * t11 + 1][2 * t13][t15] >= Y[t9][2 * t11 + 1][2 * t13 + 1][t15])) ? 2 : ((Y[t9][2 * t11][2 * t13 + 1][t15] >= Y[t9][2 * t11 + 1][2 * t13 + 1][t15]) ? 1 : 3)));;
        }
      }
    }
  }
}

}
}

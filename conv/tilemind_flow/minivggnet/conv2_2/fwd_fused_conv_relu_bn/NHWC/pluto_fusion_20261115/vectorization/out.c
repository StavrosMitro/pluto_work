/* Equivalent canonical forward+ReLU statements, without inherited skew, then training BN in one SCoP.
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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18;
 register int lbv, ubv;
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_sqsum[t17] = 0.0f;;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  O[0][0][0][t17] = bias[t17];;
}
for (t6=0;t6<=2;t6++) {
  for (t8=0;t8<=63;t8++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t17=lbv;t17<=ubv;t17++) {
      O[0][0][0][t17] += (I[0][0][t6][t8] * W[0][t6][t8][t17]);;
    }
  }
}
for (t6=2;t6<=4;t6++) {
  for (t8=0;t8<=63;t8++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t17=lbv;t17<=ubv;t17++) {
      O[0][0][0][t17] += (I[0][1][t6 - 2][t8] * W[1][t6 - 2][t8][t17]);;
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_sum[t17] = 0.0f;;
}
for (t6=4;t6<=6;t6++) {
  for (t8=0;t8<=63;t8++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t17=lbv;t17<=ubv;t17++) {
      O[0][0][0][t17] += (I[0][2][t6 - 4][t8] * W[2][t6 - 4][t8][t17]);;
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  R[0][0][0][t17] = ((O[0][0][0][t17] > 0.0f) ? O[0][0][0][t17] : 0.0f);;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_sum[t17] += R[0][0][0][t17];;
}
for (t6=1;t6<=15;t6++) {
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t17=lbv;t17<=ubv;t17++) {
    O[0][0][t6][t17] = bias[t17];;
  }
  for (t8=0;t8<=2;t8++) {
    for (t10=2*t8;t10<=2*t8+2;t10++) {
      for (t12=0;t12<=63;t12++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t17=lbv;t17<=ubv;t17++) {
          O[0][0][t6][t17] += (I[0][t8][t6 - 2 * t8 + t10][t12] * W[t8][-2 * t8 + t10][t12][t17]);;
        }
      }
    }
  }
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t17=lbv;t17<=ubv;t17++) {
    R[0][0][t6][t17] = ((O[0][0][t6][t17] > 0.0f) ? O[0][0][t6][t17] : 0.0f);;
  }
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t17=lbv;t17<=ubv;t17++) {
    bn_sum[t17] += R[0][0][t6][t17];;
  }
}
for (t6=1;t6<=15;t6++) {
  for (t8=0;t8<=15;t8++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t17=lbv;t17<=ubv;t17++) {
      O[0][t6][t8][t17] = bias[t17];;
    }
    for (t10=0;t10<=2;t10++) {
      for (t12=2*t10;t12<=2*t10+2;t12++) {
        for (t14=0;t14<=63;t14++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t17=lbv;t17<=ubv;t17++) {
            O[0][t6][t8][t17] += (I[0][t6 + t10][t8 - 2 * t10 + t12][t14] * W[t10][-2 * t10 + t12][t14][t17]);;
          }
        }
      }
    }
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t17=lbv;t17<=ubv;t17++) {
      R[0][t6][t8][t17] = ((O[0][t6][t8][t17] > 0.0f) ? O[0][t6][t8][t17] : 0.0f);;
    }
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t17=lbv;t17<=ubv;t17++) {
      bn_sum[t17] += R[0][t6][t8][t17];;
    }
  }
}
for (t6=1;t6<=31;t6++) {
  for (t8=0;t8<=15;t8++) {
    for (t10=0;t10<=15;t10++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        O[t6][t8][t10][t17] = bias[t17];;
      }
      for (t12=0;t12<=2;t12++) {
        for (t14=2*t12;t14<=2*t12+2;t14++) {
          for (t16=0;t16<=63;t16++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t17=lbv;t17<=ubv;t17++) {
              O[t6][t8][t10][t17] += (I[t6][t8 + t12][t10 - 2 * t12 + t14][t16] * W[t12][-2 * t12 + t14][t16][t17]);;
            }
          }
        }
      }
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        R[t6][t8][t10][t17] = ((O[t6][t8][t10][t17] > 0.0f) ? O[t6][t8][t10][t17] : 0.0f);;
      }
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        bn_sum[t17] += R[t6][t8][t10][t17];;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_mean[t17] = (bn_sum[t17] * (1.0f / 8192));;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_running_mean[t17] = (((1.0f - 0.1f) * bn_running_mean[t17]) + (0.1f * bn_mean[t17]));;
}
for (t6=31;t6<=62;t6++) {
  for (t8=15;t8<=30;t8++) {
    for (t10=15;t10<=30;t10++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        bn_sqsum[t17] += ((R[t6 - 31][t8 - 15][t10 - 15][t17] - bn_mean[t17]) * (R[t6 - 31][t8 - 15][t10 - 15][t17] - bn_mean[t17]));;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_var[t17] = (bn_sqsum[t17] * (1.0f / 8192));;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_invstd[0][t17] = (1.0f / sqrtf(bn_var[t17] + 0.00001));;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  Xnorm[0][0][0][t17] = ((R[0][0][0][t17] - bn_mean[t17]) * bn_invstd[0][t17]);;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  Y[0][0][0][t17] = ((bn_gamma[t17] * Xnorm[0][0][0][t17]) + bn_beta[t17]);;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t17=lbv;t17<=ubv;t17++) {
  bn_running_var[t17] = (((1.0f - 0.1f) * bn_running_var[t17]) + (0.1f * (bn_var[t17] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
}
for (t6=31;t6<=45;t6++) {
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t17=lbv;t17<=ubv;t17++) {
    Xnorm[0][0][t6 - 30][t17] = ((R[0][0][t6 - 30][t17] - bn_mean[t17]) * bn_invstd[0][t17]);;
  }
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t17=lbv;t17<=ubv;t17++) {
    Y[0][0][t6 - 30][t17] = ((bn_gamma[t17] * Xnorm[0][0][t6 - 30][t17]) + bn_beta[t17]);;
  }
}
for (t6=31;t6<=45;t6++) {
  for (t8=30;t8<=45;t8++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t17=lbv;t17<=ubv;t17++) {
      Xnorm[0][t6 - 30][t8 - 30][t17] = ((R[0][t6 - 30][t8 - 30][t17] - bn_mean[t17]) * bn_invstd[0][t17]);;
    }
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t17=lbv;t17<=ubv;t17++) {
      Y[0][t6 - 30][t8 - 30][t17] = ((bn_gamma[t17] * Xnorm[0][t6 - 30][t8 - 30][t17]) + bn_beta[t17]);;
    }
  }
}
for (t6=63;t6<=93;t6++) {
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t17=lbv;t17<=ubv;t17++) {
    bn_invstd[t6 - 62][t17] = (1.0f / sqrtf(bn_var[t17] + 0.00001));;
  }
  for (t8=30;t8<=45;t8++) {
    for (t10=30;t10<=45;t10++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        Xnorm[t6 - 62][t8 - 30][t10 - 30][t17] = ((R[t6 - 62][t8 - 30][t10 - 30][t17] - bn_mean[t17]) * bn_invstd[t6 - 62][t17]);;
      }
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t17=lbv;t17<=ubv;t17++) {
        Y[t6 - 62][t8 - 30][t10 - 30][t17] = ((bn_gamma[t17] * Xnorm[t6 - 62][t8 - 30][t10 - 30][t17]) + bn_beta[t17]);;
      }
    }
  }
}
}

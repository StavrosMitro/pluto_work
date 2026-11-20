#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];
float R[32][64][16][16];
float bn_mean[64];
float bn_var[64];
float bn_gamma[64];
float bn_beta[64];
float bn_running_mean[64];
float bn_running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float bn_invstd[32][64];
float Xnorm[32][64][16][16];
float Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void)
{
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  register int lbv;
  register int ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=46;t4++) {
    if (t4 == 0) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        bn_sqsum[t5] = 0.0f;;
        bn_sum[t5] = 0.0f;;
        for (t7=0;t7<=1;t7++) {
          for (t9=0;t9<=15;t9++) {
            for (t11=0;t11<=15;t11++) {
              O[t7][t5][t9][t11] = bias[t5];;
            }
            for (t11=0;t11<=63;t11++) {
              for (t13=2*t11;t13<=2*t11+2;t13++) {
                for (t15=2*t11+2*t13;t15<=2*t11+2*t13+2;t15++) {
                  for (t17=0;t17<=15;t17++) {
                    O[t7][t5][t9][t17] += (I[t7][t11][t9 - 2 * t11 + t13][-2 * t11 - 2 * t13 + t15 + t17] * W[t5][t11][-2 * t11 + t13][-2 * t11 - 2 * t13 + t15]);;
                  }
                }
              }
            }
            for (t11=0;t11<=15;t11++) {
              R[t7][t5][t9][t11] = ((O[t7][t5][t9][t11] > 0.0f) ? O[t7][t5][t9][t11] : 0.0f);;
              bn_sum[t5] += R[t7][t5][t9][t11];;
            }
          }
        }
        bn_mean[t5] = (bn_sum[t5] * (1.0f / 8192));;
        bn_running_mean[t5] = (((1.0f - 0.1f) * bn_running_mean[t5]) + (0.1f * bn_mean[t5]));;
        bn_var[t5] = (bn_sqsum[t5] * (1.0f / 8192));;
        bn_invstd[0][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
        Xnorm[0][t5][0][0] = ((R[0][t5][0][0] - bn_mean[t5]) * bn_invstd[0][t5]);;
        Y[0][t5][0][0] = ((bn_gamma[t5] * Xnorm[0][t5][0][0]) + bn_beta[t5]);;
        bn_running_var[t5] = (((1.0f - 0.1f) * bn_running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
      }
    }
    if (t4 == 15) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t7=30;t7<=31;t7++) {
          for (t9=0;t9<=15;t9++) {
            for (t11=0;t11<=15;t11++) {
              O[t7][t5][t9][t11] = bias[t5];;
            }
            for (t11=0;t11<=63;t11++) {
              for (t13=2*t11;t13<=2*t11+2;t13++) {
                for (t15=2*t11+2*t13;t15<=2*t11+2*t13+2;t15++) {
                  for (t17=0;t17<=15;t17++) {
                    O[t7][t5][t9][t17] += (I[t7][t11][t9 - 2 * t11 + t13][-2 * t11 - 2 * t13 + t15 + t17] * W[t5][t11][-2 * t11 + t13][-2 * t11 - 2 * t13 + t15]);;
                  }
                }
              }
            }
            for (t11=0;t11<=15;t11++) {
              R[t7][t5][t9][t11] = ((O[t7][t5][t9][t11] > 0.0f) ? O[t7][t5][t9][t11] : 0.0f);;
              bn_sum[t5] += R[t7][t5][t9][t11];;
            }
          }
        }
        for (t9=15;t9<=30;t9++) {
          for (t11=15;t11<=30;t11++) {
            bn_sqsum[t5] += ((R[31 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]) * (R[31 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]));;
          }
        }
        Xnorm[0][t5][0][31 - 30] = ((R[0][t5][0][31 - 30] - bn_mean[t5]) * bn_invstd[0][t5]);;
        Y[0][t5][0][31 - 30] = ((bn_gamma[t5] * Xnorm[0][t5][0][31 - 30]) + bn_beta[t5]);;
        for (t9=30;t9<=45;t9++) {
          Xnorm[0][t5][31 - 30][t9 - 30] = ((R[0][t5][31 - 30][t9 - 30] - bn_mean[t5]) * bn_invstd[0][t5]);;
          Y[0][t5][31 - 30][t9 - 30] = ((bn_gamma[t5] * Xnorm[0][t5][31 - 30][t9 - 30]) + bn_beta[t5]);;
        }
      }
    }
    if ((t4 >= 1) && (t4 <= 14)) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t7=2*t4;t7<=2*t4+1;t7++) {
          for (t9=0;t9<=15;t9++) {
            for (t11=0;t11<=15;t11++) {
              O[t7][t5][t9][t11] = bias[t5];;
            }
            for (t11=0;t11<=63;t11++) {
              for (t13=2*t11;t13<=2*t11+2;t13++) {
                for (t15=2*t11+2*t13;t15<=2*t11+2*t13+2;t15++) {
                  for (t17=0;t17<=15;t17++) {
                    O[t7][t5][t9][t17] += (I[t7][t11][t9 - 2 * t11 + t13][-2 * t11 - 2 * t13 + t15 + t17] * W[t5][t11][-2 * t11 + t13][-2 * t11 - 2 * t13 + t15]);;
                  }
                }
              }
            }
            for (t11=0;t11<=15;t11++) {
              R[t7][t5][t9][t11] = ((O[t7][t5][t9][t11] > 0.0f) ? O[t7][t5][t9][t11] : 0.0f);;
              bn_sum[t5] += R[t7][t5][t9][t11];;
            }
          }
        }
      }
    }
    if ((t4 >= 16) && (t4 <= 22)) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t7=2*t4;t7<=2*t4+1;t7++) {
          for (t9=15;t9<=30;t9++) {
            for (t11=15;t11<=30;t11++) {
              bn_sqsum[t5] += ((R[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]) * (R[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]));;
            }
          }
        }
        for (t7=2*t4;t7<=2*t4+1;t7++) {
          Xnorm[0][t5][0][t7 - 30] = ((R[0][t5][0][t7 - 30] - bn_mean[t5]) * bn_invstd[0][t5]);;
          Y[0][t5][0][t7 - 30] = ((bn_gamma[t5] * Xnorm[0][t5][0][t7 - 30]) + bn_beta[t5]);;
        }
        for (t7=2*t4;t7<=2*t4+1;t7++) {
          for (t9=30;t9<=45;t9++) {
            Xnorm[0][t5][t7 - 30][t9 - 30] = ((R[0][t5][t7 - 30][t9 - 30] - bn_mean[t5]) * bn_invstd[0][t5]);;
            Y[0][t5][t7 - 30][t9 - 30] = ((bn_gamma[t5] * Xnorm[0][t5][t7 - 30][t9 - 30]) + bn_beta[t5]);;
          }
        }
      }
    }
    if (t4 == 31) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t9=15;t9<=30;t9++) {
          for (t11=15;t11<=30;t11++) {
            bn_sqsum[t5] += ((R[62 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]) * (R[62 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]));;
          }
        }
        bn_invstd[63 - 62][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
        for (t9=30;t9<=45;t9++) {
          for (t11=30;t11<=45;t11++) {
            Xnorm[63 - 62][t5][t9 - 30][t11 - 30] = ((R[63 - 62][t5][t9 - 30][t11 - 30] - bn_mean[t5]) * bn_invstd[63 - 62][t5]);;
            Y[63 - 62][t5][t9 - 30][t11 - 30] = ((bn_gamma[t5] * Xnorm[63 - 62][t5][t9 - 30][t11 - 30]) + bn_beta[t5]);;
          }
        }
      }
    }
    if ((t4 >= 23) && (t4 <= 30)) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t7=2*t4;t7<=2*t4+1;t7++) {
          for (t9=15;t9<=30;t9++) {
            for (t11=15;t11<=30;t11++) {
              bn_sqsum[t5] += ((R[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]) * (R[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]));;
            }
          }
        }
      }
    }
    if (t4 >= 32) {
      for (t5=32*t2;t5<=32*t2+31;t5++) {
        for (t7=2*t4;t7<=2*t4+1;t7++) {
          bn_invstd[t7 - 62][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
          for (t9=30;t9<=45;t9++) {
            for (t11=30;t11<=45;t11++) {
              Xnorm[t7 - 62][t5][t9 - 30][t11 - 30] = ((R[t7 - 62][t5][t9 - 30][t11 - 30] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
              Y[t7 - 62][t5][t9 - 30][t11 - 30] = ((bn_gamma[t5] * Xnorm[t7 - 62][t5][t9 - 30][t11 - 30]) + bn_beta[t5]);;
            }
          }
        }
      }
    }
  }
}
}

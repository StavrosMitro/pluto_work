#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_bn(void) {
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7, prior_prior_t8, prior_prior_t9, prior_prior_t10, prior_prior_t11, prior_prior_t12, prior_prior_t13, prior_prior_t14;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11, prior_t12;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22;
 register int lbv, ubv;
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t21=lbv;t21<=ubv;t21++) {
  bn_sqsum[t21] = 0.0f;;
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t21=lbv;t21<=ubv;t21++) {
  bn_sum[t21] = 0.0f;;
}
for (t6=0;t6<=1;t6++) {
  for (t8=0;t8<=3;t8++) {
    for (t10=16*t6;t10<=16*t6+15;t10++) {
      for (t12=8*t8;t12<=8*t8+7;t12++) {
        for (t14=0;t14<=31;t14++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t21=lbv;t21<=ubv;t21++) {
            O[t10][t12][t14][t21] = bias[t21];;
          }
        }
      }
    }
  }
}
for (t6=0;t6<=1;t6++) {
  for (t8=0;t8<=3;t8++) {
    for (t10=16*t6;t10<=16*t6+15;t10++) {
      for (t12=8*t8;t12<=8*t8+7;t12++) {
        for (t14=0;t14<=31;t14++) {
          for (t16=0;t16<=2;t16++) {
            for (t18=2*t16;t18<=2*t16+2;t18++) {
              for (t20=0;t20<=31;t20++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t21=lbv;t21<=ubv;t21++) {
                  O[t10][t12][t14][t21] += (I[t10][t12 + t16][t14 - 2 * t16 + t18][t20] * W[t16][-2 * t16 + t18][t20][t21]);;
                }
              }
            }
          }
        }
      }
    }
  }
}
for (t6=0;t6<=1;t6++) {
  for (t8=0;t8<=3;t8++) {
    for (t10=16*t6;t10<=16*t6+15;t10++) {
      for (t12=8*t8;t12<=8*t8+7;t12++) {
        for (t14=0;t14<=31;t14++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t21=lbv;t21<=ubv;t21++) {
            R[t10][t12][t14][t21] = ((O[t10][t12][t14][t21] > 0.0f) ? O[t10][t12][t14][t21] : 0.0f);;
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
      for (t21=lbv;t21<=ubv;t21++) {
        bn_sum[t21] += R[t6][t8][t10][t21];;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t21=lbv;t21<=ubv;t21++) {
  bn_mean[t21] = (bn_sum[t21] * (1.0f / 32768));;
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t21=lbv;t21<=ubv;t21++) {
  bn_running_mean[t21] = (((1.0f - 0.1f) * bn_running_mean[t21]) + (0.1f * bn_mean[t21]));;
}
for (t6=0;t6<=31;t6++) {
  for (t8=0;t8<=31;t8++) {
    for (t10=0;t10<=31;t10++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t21=lbv;t21<=ubv;t21++) {
        bn_sqsum[t21] += ((R[t6][t8][t10][t21] - bn_mean[t21]) * (R[t6][t8][t10][t21] - bn_mean[t21]));;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t21=lbv;t21<=ubv;t21++) {
  bn_var[t21] = (bn_sqsum[t21] * (1.0f / 32768));;
}
for (t6=0;t6<=31;t6++) {
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t21=lbv;t21<=ubv;t21++) {
    bn_invstd[t6][t21] = (1.0f / sqrtf(bn_var[t21] + 0.00001));;
  }
}
for (t6=0;t6<=31;t6++) {
  for (t8=0;t8<=31;t8++) {
    for (t10=0;t10<=31;t10++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t21=lbv;t21<=ubv;t21++) {
        Xnorm[t6][t8][t10][t21] = ((R[t6][t8][t10][t21] - bn_mean[t21]) * bn_invstd[t6][t21]);;
      }
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t21=lbv;t21<=ubv;t21++) {
        Y[t6][t8][t10][t21] = ((bn_gamma[t21] * Xnorm[t6][t8][t10][t21]) + bn_beta[t21]);;
      }
    }
  }
}
lbv=0;
ubv=31;
#pragma ivdep
#pragma vector always
for (t21=lbv;t21<=ubv;t21++) {
  bn_running_var[t21] = (((1.0f - 0.1f) * bn_running_var[t21]) + (0.1f * (bn_var[t21] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

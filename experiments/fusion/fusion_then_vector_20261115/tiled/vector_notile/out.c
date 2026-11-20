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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  bn_sqsum[t2] = 0.0f;;
  bn_sum[t2] = 0.0f;;
  for (t4=0;t4<=1;t4++) {
    for (t6=0;t6<=3;t6++) {
      for (t8=16*t4;t8<=16*t4+15;t8++) {
        for (t10=8*t6;t10<=8*t6+7;t10++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t12=lbv;t12<=ubv;t12++) {
            O[t8][t10][t12][t2] = bias[t2];;
          }
        }
      }
    }
  }
  for (t4=0;t4<=1;t4++) {
    for (t6=0;t6<=3;t6++) {
      for (t8=16*t4;t8<=16*t4+15;t8++) {
        for (t10=8*t6;t10<=8*t6+7;t10++) {
          for (t12=0;t12<=31;t12++) {
            for (t14=0;t14<=2;t14++) {
              for (t16=2*t14;t16<=2*t14+2;t16++) {
                for (t18=0;t18<=31;t18++) {
                  O[t8][t10][t12][t2] += (I[t8][t10 + t14][t12 - 2 * t14 + t16][t18] * W[t14][-2 * t14 + t16][t18][t2]);;
                }
              }
            }
          }
        }
      }
    }
  }
  for (t4=0;t4<=1;t4++) {
    for (t6=0;t6<=3;t6++) {
      for (t8=16*t4;t8<=16*t4+15;t8++) {
        for (t10=8*t6;t10<=8*t6+7;t10++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t12=lbv;t12<=ubv;t12++) {
            R[t8][t10][t12][t2] = ((O[t8][t10][t12][t2] > 0.0f) ? O[t8][t10][t12][t2] : 0.0f);;
          }
        }
      }
    }
  }
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        bn_sum[t2] += R[t4][t6][t8][t2];;
      }
    }
  }
  bn_mean[t2] = (bn_sum[t2] * (1.0f / 32768));;
  bn_running_mean[t2] = (((1.0f - 0.1f) * bn_running_mean[t2]) + (0.1f * bn_mean[t2]));;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        bn_sqsum[t2] += ((R[t4][t6][t8][t2] - bn_mean[t2]) * (R[t4][t6][t8][t2] - bn_mean[t2]));;
      }
    }
  }
  bn_var[t2] = (bn_sqsum[t2] * (1.0f / 32768));;
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    bn_invstd[t4][t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
  }
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        Xnorm[t4][t6][t8][t2] = ((R[t4][t6][t8][t2] - bn_mean[t2]) * bn_invstd[t4][t2]);;
        Y[t4][t6][t8][t2] = ((bn_gamma[t2] * Xnorm[t4][t6][t8][t2]) + bn_beta[t2]);;
      }
    }
  }
  bn_running_var[t2] = (((1.0f - 0.1f) * bn_running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

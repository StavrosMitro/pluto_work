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
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11, prior_t12, prior_t13, prior_t14;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  bn_sqsum[t1] = 0.0f;;
  bn_sum[t1] = 0.0f;;
  for (t3=0;t3<=1;t3++) {
    for (t4=0;t4<=3;t4++) {
      for (t5=16*t3;t5<=16*t3+15;t5++) {
        for (t6=8*t4;t6<=8*t4+7;t6++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            O[t5][t6][t7][t1] = bias[t1];;
          }
        }
      }
    }
  }
  for (t3=0;t3<=1;t3++) {
    for (t4=0;t4<=3;t4++) {
      for (t5=16*t3;t5<=16*t3+15;t5++) {
        for (t6=8*t4;t6<=8*t4+7;t6++) {
          for (t7=0;t7<=31;t7++) {
            for (t8=0;t8<=2;t8++) {
              for (t9=2*t8;t9<=2*t8+2;t9++) {
                for (t10=0;t10<=31;t10++) {
                  O[t5][t6][t7][t1] += (I[t5][t6 + t8][t7 + (-2*t8+t9)][t10] * W[t8][(-2*t8+t9)][t10][t1]);;
                }
              }
            }
          }
        }
      }
    }
  }
  for (t3=0;t3<=1;t3++) {
    for (t4=0;t4<=3;t4++) {
      for (t5=16*t3;t5<=16*t3+15;t5++) {
        for (t6=8*t4;t6<=8*t4+7;t6++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            R[t5][t6][t7][t1] = ((O[t5][t6][t7][t1] > 0.0f) ? O[t5][t6][t7][t1] : 0.0f);;
          }
        }
      }
    }
  }
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        bn_sum[t1] += R[t3][t4][t5][t1];;
      }
    }
  }
  bn_mean[t1] = (bn_sum[t1] * (1.0f / 32768));;
  bn_running_mean[t1] = (((1.0f - 0.1f) * bn_running_mean[t1]) + (0.1f * bn_mean[t1]));;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        bn_sqsum[t1] += ((R[t3][t4][t5][t1] - bn_mean[t1]) * (R[t3][t4][t5][t1] - bn_mean[t1]));;
      }
    }
  }
  bn_var[t1] = (bn_sqsum[t1] * (1.0f / 32768));;
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    bn_invstd[t3][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  }
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        Xnorm[t3][t4][t5][t1] = ((R[t3][t4][t5][t1] - bn_mean[t1]) * bn_invstd[t3][t1]);;
        Y[t3][t4][t5][t1] = ((bn_gamma[t1] * Xnorm[t3][t4][t5][t1]) + bn_beta[t1]);;
      }
    }
  }
  bn_running_var[t1] = (((1.0f - 0.1f) * bn_running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

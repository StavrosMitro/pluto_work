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
#pragma scop





for (prior_t1=0;prior_t1<=31;prior_t1++) {
  bn_sqsum[prior_t1] = 0.0f;;
  bn_sum[prior_t1] = 0.0f;;
  for (prior_t3=0;prior_t3<=1;prior_t3++) {
    for (prior_t4=0;prior_t4<=3;prior_t4++) {
      for (prior_t5=16*prior_t3;prior_t5<=16*prior_t3+15;prior_t5++) {
        for (prior_t6=8*prior_t4;prior_t6<=8*prior_t4+7;prior_t6++) {
          for (prior_t7=0;prior_t7<=31;prior_t7++) {
            O[prior_t5][prior_t6][prior_t7][prior_t1] = bias[prior_t1];;
          }
        }
      }
    }
  }
  for (prior_t3=0;prior_t3<=1;prior_t3++) {
    for (prior_t4=0;prior_t4<=3;prior_t4++) {
      for (prior_t5=16*prior_t3;prior_t5<=16*prior_t3+15;prior_t5++) {
        for (prior_t6=8*prior_t4;prior_t6<=8*prior_t4+7;prior_t6++) {
          for (prior_t7=0;prior_t7<=31;prior_t7++) {
            for (prior_t8=0;prior_t8<=2;prior_t8++) {
              for (prior_t9=2*prior_t8;prior_t9<=2*prior_t8+2;prior_t9++) {
                for (prior_t10=0;prior_t10<=31;prior_t10++) {
                  O[prior_t5][prior_t6][prior_t7][prior_t1] += (I[prior_t5][prior_t6 + prior_t8][prior_t7 + (-2*prior_t8+prior_t9)][prior_t10] * W[prior_t8][(-2*prior_t8+prior_t9)][prior_t10][prior_t1]);;
                }
              }
            }
          }
        }
      }
    }
  }
  for (prior_t3=0;prior_t3<=1;prior_t3++) {
    for (prior_t4=0;prior_t4<=3;prior_t4++) {
      for (prior_t5=16*prior_t3;prior_t5<=16*prior_t3+15;prior_t5++) {
        for (prior_t6=8*prior_t4;prior_t6<=8*prior_t4+7;prior_t6++) {
          for (prior_t7=0;prior_t7<=31;prior_t7++) {
            R[prior_t5][prior_t6][prior_t7][prior_t1] = ((O[prior_t5][prior_t6][prior_t7][prior_t1] > 0.0f) ? O[prior_t5][prior_t6][prior_t7][prior_t1] : 0.0f);;
          }
        }
      }
    }
  }
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        bn_sum[prior_t1] += R[prior_t3][prior_t4][prior_t5][prior_t1];;
      }
    }
  }
  bn_mean[prior_t1] = (bn_sum[prior_t1] * (1.0f / 32768));;
  bn_running_mean[prior_t1] = (((1.0f - 0.1f) * bn_running_mean[prior_t1]) + (0.1f * bn_mean[prior_t1]));;
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        bn_sqsum[prior_t1] += ((R[prior_t3][prior_t4][prior_t5][prior_t1] - bn_mean[prior_t1]) * (R[prior_t3][prior_t4][prior_t5][prior_t1] - bn_mean[prior_t1]));;
      }
    }
  }
  bn_var[prior_t1] = (bn_sqsum[prior_t1] * (1.0f / 32768));;
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    bn_invstd[prior_t3][prior_t1] = (1.0f / sqrtf(bn_var[prior_t1] + 0.00001));;
  }
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        Xnorm[prior_t3][prior_t4][prior_t5][prior_t1] = ((R[prior_t3][prior_t4][prior_t5][prior_t1] - bn_mean[prior_t1]) * bn_invstd[prior_t3][prior_t1]);;
        Y[prior_t3][prior_t4][prior_t5][prior_t1] = ((bn_gamma[prior_t1] * Xnorm[prior_t3][prior_t4][prior_t5][prior_t1]) + bn_beta[prior_t1]);;
      }
    }
  }
  bn_running_var[prior_t1] = (((1.0f - 0.1f) * bn_running_var[prior_t1]) + (0.1f * (bn_var[prior_t1] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}


#pragma endscop
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][34][34][32],W[3][3][32][32],bias[32],O[32][32][32][32],R[32][32][32][32];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_bn(void) {
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11;
 register int prior_lbv, prior_ubv;
#pragma scop



for (prior_t1=0;prior_t1<=1;prior_t1++) {
  for (prior_t2=16*prior_t1;prior_t2<=16*prior_t1+15;prior_t2++) {
    bn_sqsum[prior_t2] = 0.0f;;
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        prior_lbv=0;
        prior_ubv=31;


        for (prior_t6=prior_lbv;prior_t6<=prior_ubv;prior_t6++) {
          O[prior_t4][prior_t5][prior_t6][prior_t2] = bias[prior_t2];;
        }
      }
    }
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        for (prior_t6=0;prior_t6<=31;prior_t6++) {
          for (prior_t7=0;prior_t7<=2;prior_t7++) {
            for (prior_t8=2*prior_t7;prior_t8<=2*prior_t7+2;prior_t8++) {
              for (prior_t9=0;prior_t9<=31;prior_t9++) {
                O[prior_t4][prior_t5][prior_t6][prior_t2] += (I[prior_t4][prior_t5 + prior_t7][prior_t6 + (-2*prior_t7+prior_t8)][prior_t9] * W[prior_t7][(-2*prior_t7+prior_t8)][prior_t9][prior_t2]);;
              }
            }
          }
        }
      }
    }
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        prior_lbv=0;
        prior_ubv=31;


        for (prior_t6=prior_lbv;prior_t6<=prior_ubv;prior_t6++) {
          R[prior_t4][prior_t5][prior_t6][prior_t2] = ((O[prior_t4][prior_t5][prior_t6][prior_t2] > 0.0f) ? O[prior_t4][prior_t5][prior_t6][prior_t2] : 0.0f);;
        }
      }
    }
    bn_sum[prior_t2] = 0.0f;;
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        for (prior_t6=0;prior_t6<=31;prior_t6++) {
          bn_sum[prior_t2] += R[prior_t4][prior_t5][prior_t6][prior_t2];;
        }
      }
    }
    bn_mean[prior_t2] = (bn_sum[prior_t2] * (1.0f / 32768));;
    bn_running_mean[prior_t2] = (((1.0f - 0.1f) * bn_running_mean[prior_t2]) + (0.1f * bn_mean[prior_t2]));;
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        for (prior_t6=0;prior_t6<=31;prior_t6++) {
          bn_sqsum[prior_t2] += ((R[prior_t4][prior_t5][prior_t6][prior_t2] - bn_mean[prior_t2]) * (R[prior_t4][prior_t5][prior_t6][prior_t2] - bn_mean[prior_t2]));;
        }
      }
    }
    bn_var[prior_t2] = (bn_sqsum[prior_t2] * (1.0f / 32768));;
    prior_lbv=0;
    prior_ubv=31;


    for (prior_t4=prior_lbv;prior_t4<=prior_ubv;prior_t4++) {
      bn_invstd[prior_t4][prior_t2] = (1.0f / sqrtf(bn_var[prior_t2] + 0.00001));;
    }
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=0;prior_t5<=31;prior_t5++) {
        prior_lbv=0;
        prior_ubv=31;


        for (prior_t6=prior_lbv;prior_t6<=prior_ubv;prior_t6++) {
          Xnorm[prior_t4][prior_t5][prior_t6][prior_t2] = ((R[prior_t4][prior_t5][prior_t6][prior_t2] - bn_mean[prior_t2]) * bn_invstd[prior_t4][prior_t2]);;
          Y[prior_t4][prior_t5][prior_t6][prior_t2] = ((bn_gamma[prior_t2] * Xnorm[prior_t4][prior_t5][prior_t6][prior_t2]) + bn_beta[prior_t2]);;
        }
      }
    }
    bn_running_var[prior_t2] = (((1.0f - 0.1f) * bn_running_var[prior_t2]) + (0.1f * (bn_var[prior_t2] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
  }
}


#pragma endscop
}

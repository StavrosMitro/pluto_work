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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=16*t2;t4<=16*t2+15;t4++) {
    bn_sqsum[t4] = 0.0f;;
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t8][t10][t4] = bias[t4];;
        }
      }
    }
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        for (t10=0;t10<=31;t10++) {
          for (t12=0;t12<=2;t12++) {
            for (t14=2*t12;t14<=2*t12+2;t14++) {
              for (t16=0;t16<=31;t16++) {
                O[t6][t8][t10][t4] += (I[t6][t8 + t12][t10 - 2 * t12 + t14][t16] * W[t12][-2 * t12 + t14][t16][t4]);;
              }
            }
          }
        }
      }
    }
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          R[t6][t8][t10][t4] = ((O[t6][t8][t10][t4] > 0.0f) ? O[t6][t8][t10][t4] : 0.0f);;
        }
      }
    }
    bn_sum[t4] = 0.0f;;
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        for (t10=0;t10<=31;t10++) {
          bn_sum[t4] += R[t6][t8][t10][t4];;
        }
      }
    }
    bn_mean[t4] = (bn_sum[t4] * (1.0f / 32768));;
    bn_running_mean[t4] = (((1.0f - 0.1f) * bn_running_mean[t4]) + (0.1f * bn_mean[t4]));;
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        for (t10=0;t10<=31;t10++) {
          bn_sqsum[t4] += ((R[t6][t8][t10][t4] - bn_mean[t4]) * (R[t6][t8][t10][t4] - bn_mean[t4]));;
        }
      }
    }
    bn_var[t4] = (bn_sqsum[t4] * (1.0f / 32768));;
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t6=lbv;t6<=ubv;t6++) {
      bn_invstd[t6][t4] = (1.0f / sqrtf(bn_var[t4] + 0.00001));;
    }
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          Xnorm[t6][t8][t10][t4] = ((R[t6][t8][t10][t4] - bn_mean[t4]) * bn_invstd[t6][t4]);;
          Y[t6][t8][t10][t4] = ((bn_gamma[t4] * Xnorm[t6][t8][t10][t4]) + bn_beta[t4]);;
        }
      }
    }
    bn_running_var[t4] = (((1.0f - 0.1f) * bn_running_var[t4]) + (0.1f * (bn_var[t4] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
  }
}
}

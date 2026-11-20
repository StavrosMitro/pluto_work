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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=16*t1;t2<=16*t1+15;t2++) {
    bn_sqsum[t2] = 0.0f;;
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          O[t4][t5][t6][t2] = bias[t2];;
        }
      }
    }
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        for (t6=0;t6<=31;t6++) {
          for (t7=0;t7<=2;t7++) {
            for (t8=2*t7;t8<=2*t7+2;t8++) {
              for (t9=0;t9<=31;t9++) {
                O[t4][t5][t6][t2] += (I[t4][t5 + t7][t6 + (-2*t7+t8)][t9] * W[t7][(-2*t7+t8)][t9][t2]);;
              }
            }
          }
        }
      }
    }
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          R[t4][t5][t6][t2] = ((O[t4][t5][t6][t2] > 0.0f) ? O[t4][t5][t6][t2] : 0.0f);;
        }
      }
    }
    bn_sum[t2] = 0.0f;;
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        for (t6=0;t6<=31;t6++) {
          bn_sum[t2] += R[t4][t5][t6][t2];;
        }
      }
    }
    bn_mean[t2] = (bn_sum[t2] * (1.0f / 32768));;
    bn_running_mean[t2] = (((1.0f - 0.1f) * bn_running_mean[t2]) + (0.1f * bn_mean[t2]));;
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        for (t6=0;t6<=31;t6++) {
          bn_sqsum[t2] += ((R[t4][t5][t6][t2] - bn_mean[t2]) * (R[t4][t5][t6][t2] - bn_mean[t2]));;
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
      for (t5=0;t5<=31;t5++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          Xnorm[t4][t5][t6][t2] = ((R[t4][t5][t6][t2] - bn_mean[t2]) * bn_invstd[t4][t2]);;
          Y[t4][t5][t6][t2] = ((bn_gamma[t2] * Xnorm[t4][t5][t6][t2]) + bn_beta[t2]);;
        }
      }
    }
    bn_running_var[t2] = (((1.0f - 0.1f) * bn_running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
  }
}
}

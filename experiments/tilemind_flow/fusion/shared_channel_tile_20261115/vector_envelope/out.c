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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22;
 register int lbv, ubv;
for (t8=0;t8<=31;t8++) {
  t21 = floord(t8,16);
  bn_sqsum[t8] = 0.0f;;
  for (t10=0;t10<=31;t10++) {
    for (t12=0;t12<=31;t12++) {
      for (t14=0;t14<=31;t14++) {
        t21 = floord(t8,16);
        O[t10][t12][t14][t8] = bias[t8];;
      }
    }
  }
  for (t10=0;t10<=31;t10++) {
    for (t12=0;t12<=31;t12++) {
      for (t14=0;t14<=31;t14++) {
        for (t16=0;t16<=2;t16++) {
          for (t18=2*t16;t18<=2*t16+2;t18++) {
            for (t20=0;t20<=31;t20++) {
              t21 = floord(t8,16);
              O[t10][t12][t14][t8] += (I[t10][t12 + t16][t14 - 2 * t16 + t18][t20] * W[t16][-2 * t16 + t18][t20][t8]);;
            }
          }
        }
      }
    }
  }
  for (t10=0;t10<=31;t10++) {
    for (t12=0;t12<=31;t12++) {
      for (t14=0;t14<=31;t14++) {
        t21 = floord(t8,16);
        R[t10][t12][t14][t8] = ((O[t10][t12][t14][t8] > 0.0f) ? O[t10][t12][t14][t8] : 0.0f);;
      }
    }
  }
  t21 = floord(t8,16);
  bn_sum[t8] = 0.0f;;
  for (t10=0;t10<=31;t10++) {
    for (t12=0;t12<=31;t12++) {
      for (t14=0;t14<=31;t14++) {
        t21 = floord(t8,16);
        bn_sum[t8] += R[t10][t12][t14][t8];;
      }
    }
  }
  t21 = floord(t8,16);
  bn_mean[t8] = (bn_sum[t8] * (1.0f / 32768));;
  t21 = floord(t8,16);
  bn_running_mean[t8] = (((1.0f - 0.1f) * bn_running_mean[t8]) + (0.1f * bn_mean[t8]));;
  for (t10=0;t10<=31;t10++) {
    for (t12=0;t12<=31;t12++) {
      for (t14=0;t14<=31;t14++) {
        t21 = floord(t8,16);
        bn_sqsum[t8] += ((R[t10][t12][t14][t8] - bn_mean[t8]) * (R[t10][t12][t14][t8] - bn_mean[t8]));;
      }
    }
  }
  t21 = floord(t8,16);
  bn_var[t8] = (bn_sqsum[t8] * (1.0f / 32768));;
  for (t10=0;t10<=31;t10++) {
    t21 = floord(t8,16);
    bn_invstd[t10][t8] = (1.0f / sqrtf(bn_var[t8] + 0.00001));;
  }
  for (t10=0;t10<=31;t10++) {
    for (t12=0;t12<=31;t12++) {
      for (t14=0;t14<=31;t14++) {
        t21 = floord(t8,16);
        Xnorm[t10][t12][t14][t8] = ((R[t10][t12][t14][t8] - bn_mean[t8]) * bn_invstd[t10][t8]);;
        t21 = floord(t8,16);
        Y[t10][t12][t14][t8] = ((bn_gamma[t8] * Xnorm[t10][t12][t14][t8]) + bn_beta[t8]);;
      }
    }
  }
  t21 = floord(t8,16);
  bn_running_var[t8] = (((1.0f - 0.1f) * bn_running_var[t8]) + (0.1f * (bn_var[t8] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

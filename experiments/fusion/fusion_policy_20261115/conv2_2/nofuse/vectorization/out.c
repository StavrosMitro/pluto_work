#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][326],W[64][64][3][3],bias[64],O[32][64][288],R[32][64][288];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
void forward_relu_bn_direct(void) {
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7, prior_prior_t8, prior_prior_t9, prior_prior_t10, prior_prior_t11, prior_prior_t12, prior_prior_t13, prior_prior_t14, prior_prior_t15, prior_prior_t16, prior_prior_t17, prior_prior_t18, prior_prior_t19, prior_prior_t20, prior_prior_t21, prior_prior_t22;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24;
 register int lbv, ubv;
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_sqsum[t3] = 0.0f;;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_sum[t3] = 0.0f;;
}
for (t7=0;t7<=31;t7++) {
  for (t9=0;t9<=63;t9++) {
    lbv=0;
    ubv=287;
#pragma ivdep
#pragma vector always
    for (t11=lbv;t11<=ubv;t11++) {
      O[t7][t9][t11] = bias[t9];;
    }
  }
}
for (t13=0;t13<=31;t13++) {
  for (t15=0;t15<=63;t15++) {
    for (t17=0;t17<=63;t17++) {
      for (t19=2*t17;t19<=2*t17+2;t19++) {
        for (t21=2*t17+2*t19;t21<=2*t17+2*t19+2;t21++) {
          lbv=0;
          ubv=287;
#pragma ivdep
#pragma vector always
          for (t23=lbv;t23<=ubv;t23++) {
            O[t13][t15][t23] += (I[t13][t17][-38 * t17 + 16 * t19 + t21 + t23] * W[t15][t17][-2 * t17 + t19][-2 * t17 - 2 * t19 + t21]);;
          }
        }
      }
    }
  }
}
for (t7=0;t7<=31;t7++) {
  for (t9=0;t9<=63;t9++) {
    lbv=0;
    ubv=287;
#pragma ivdep
#pragma vector always
    for (t11=lbv;t11<=ubv;t11++) {
      R[t7][t9][t11] = ((O[t7][t9][t11] > 0.0f) ? O[t7][t9][t11] : 0.0f);;
    }
  }
}
for (t9=0;t9<=63;t9++) {
  for (t11=0;t11<=31;t11++) {
    for (t13=15*t11;t13<=15*t11+15;t13++) {
      for (t15=15*t11+15*t13;t15<=15*t11+15*t13+15;t15++) {
        bn_sum[t9] += R[t11][t9][-285 * t11 + 3 * t13 + t15];;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_mean[t3] = (bn_sum[t3] * (1.0f / 8192));;
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_running_mean[t3] = (((1.0f - 0.1f) * bn_running_mean[t3]) + (0.1f * bn_mean[t3]));;
}
for (t9=0;t9<=63;t9++) {
  for (t11=0;t11<=31;t11++) {
    for (t13=15*t11;t13<=15*t11+15;t13++) {
      for (t15=15*t11+15*t13;t15<=15*t11+15*t13+15;t15++) {
        bn_sqsum[t9] += ((R[t11][t9][-285 * t11 + 3 * t13 + t15] - bn_mean[t9]) * (R[t11][t9][-285 * t11 + 3 * t13 + t15] - bn_mean[t9]));;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_var[t3] = (bn_sqsum[t3] * (1.0f / 8192));;
}
for (t5=0;t5<=31;t5++) {
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t7=lbv;t7<=ubv;t7++) {
    bn_invstd[t5][t7] = (1.0f / sqrtf(bn_var[t7] + 0.00001));;
  }
}
for (t9=0;t9<=31;t9++) {
  for (t11=0;t11<=63;t11++) {
    for (t13=0;t13<=15;t13++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t15=lbv;t15<=ubv;t15++) {
        Xnorm[t9][t11][t13][t15] = ((R[t9][t11][18 * t13 + t15] - bn_mean[t11]) * bn_invstd[t9][t11]);;
      }
    }
  }
}
for (t9=0;t9<=31;t9++) {
  for (t11=0;t11<=63;t11++) {
    for (t13=0;t13<=15;t13++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t15=lbv;t15<=ubv;t15++) {
        Y[t9][t11][t13][t15] = ((bn_gamma[t11] * Xnorm[t9][t11][t13][t15]) + bn_beta[t11]);;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t3=lbv;t3<=ubv;t3++) {
  bn_running_var[t3] = (((1.0f - 0.1f) * bn_running_var[t3]) + (0.1f * (bn_var[t3] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
}
}

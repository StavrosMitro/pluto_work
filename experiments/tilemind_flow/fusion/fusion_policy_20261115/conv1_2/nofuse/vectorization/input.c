#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][32][1158],W[32][32][3][3],bias[32],O[32][32][1088],R[32][32][1088];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_bn_direct(void) {
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7, prior_prior_t8, prior_prior_t9, prior_prior_t10, prior_prior_t11, prior_prior_t12, prior_prior_t13, prior_prior_t14, prior_prior_t15, prior_prior_t16, prior_prior_t17, prior_prior_t18, prior_prior_t19, prior_prior_t20, prior_prior_t21, prior_prior_t22, prior_prior_t23, prior_prior_t24;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7;
 register int prior_lbv, prior_ubv;
#pragma scop





prior_lbv=0;
prior_ubv=31;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_sqsum[prior_t2] = 0.0f;;
}
prior_lbv=0;
prior_ubv=31;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_sum[prior_t2] = 0.0f;;
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    prior_lbv=0;
    prior_ubv=1087;


    for (prior_t4=prior_lbv;prior_t4<=prior_ubv;prior_t4++) {
      O[prior_t2][prior_t3][prior_t4] = bias[prior_t3];;
    }
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      for (prior_t5=2*prior_t4;prior_t5<=2*prior_t4+2;prior_t5++) {
        for (prior_t6=2*prior_t4+2*prior_t5;prior_t6<=2*prior_t4+2*prior_t5+2;prior_t6++) {
          prior_lbv=0;
          prior_ubv=1087;


          for (prior_t7=prior_lbv;prior_t7<=prior_ubv;prior_t7++) {
            O[prior_t2][prior_t3][prior_t7] += (I[prior_t2][prior_t4][-70 * prior_t4 + 32 * prior_t5 + prior_t6 + prior_t7] * W[prior_t3][prior_t4][-2 * prior_t4 + prior_t5][-2 * prior_t4 - 2 * prior_t5 + prior_t6]);;
          }
        }
      }
    }
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    prior_lbv=0;
    prior_ubv=1087;


    for (prior_t4=prior_lbv;prior_t4<=prior_ubv;prior_t4++) {
      R[prior_t2][prior_t3][prior_t4] = ((O[prior_t2][prior_t3][prior_t4] > 0.0f) ? O[prior_t2][prior_t3][prior_t4] : 0.0f);;
    }
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=31*prior_t3;prior_t4<=31*prior_t3+31;prior_t4++) {
      for (prior_t5=31*prior_t3+31*prior_t4;prior_t5<=31*prior_t3+31*prior_t4+31;prior_t5++) {
        bn_sum[prior_t2] += R[prior_t3][prior_t2][34 * (-31*prior_t3+prior_t4) + (-31*prior_t3-31*prior_t4+prior_t5)];;
      }
    }
  }
}
prior_lbv=0;
prior_ubv=31;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_mean[prior_t2] = (bn_sum[prior_t2] * (1.0f / 32768));;
}
prior_lbv=0;
prior_ubv=31;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_running_mean[prior_t2] = (((1.0f - 0.1f) * bn_running_mean[prior_t2]) + (0.1f * bn_mean[prior_t2]));;
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=31*prior_t3;prior_t4<=31*prior_t3+31;prior_t4++) {
      for (prior_t5=31*prior_t3+31*prior_t4;prior_t5<=31*prior_t3+31*prior_t4+31;prior_t5++) {
        bn_sqsum[prior_t2] += ((R[prior_t3][prior_t2][34 * (-31*prior_t3+prior_t4) + (-31*prior_t3-31*prior_t4+prior_t5)] - bn_mean[prior_t2]) * (R[prior_t3][prior_t2][34 * (-31*prior_t3+prior_t4) + (-31*prior_t3-31*prior_t4+prior_t5)] - bn_mean[prior_t2]));;
      }
    }
  }
}
prior_lbv=0;
prior_ubv=31;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_var[prior_t2] = (bn_sqsum[prior_t2] * (1.0f / 32768));;
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  prior_lbv=0;
  prior_ubv=31;


  for (prior_t3=prior_lbv;prior_t3<=prior_ubv;prior_t3++) {
    bn_invstd[prior_t2][prior_t3] = (1.0f / sqrtf(bn_var[prior_t3] + 0.00001));;
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      prior_lbv=0;
      prior_ubv=31;


      for (prior_t5=prior_lbv;prior_t5<=prior_ubv;prior_t5++) {
        Xnorm[prior_t2][prior_t3][prior_t4][prior_t5] = ((R[prior_t2][prior_t3][34 * prior_t4 + prior_t5] - bn_mean[prior_t3]) * bn_invstd[prior_t2][prior_t3]);;
      }
    }
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=0;prior_t4<=31;prior_t4++) {
      prior_lbv=0;
      prior_ubv=31;


      for (prior_t5=prior_lbv;prior_t5<=prior_ubv;prior_t5++) {
        Y[prior_t2][prior_t3][prior_t4][prior_t5] = ((bn_gamma[prior_t3] * Xnorm[prior_t2][prior_t3][prior_t4][prior_t5]) + bn_beta[prior_t3]);;
      }
    }
  }
}
prior_lbv=0;
prior_ubv=31;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_running_var[prior_t2] = (((1.0f - 0.1f) * bn_running_var[prior_t2]) + (0.1f * (bn_var[prior_t2] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}


#pragma endscop
}

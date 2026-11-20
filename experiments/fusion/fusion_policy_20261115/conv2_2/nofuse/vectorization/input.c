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
#pragma scop





prior_lbv=0;
prior_ubv=63;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_sqsum[prior_t2] = 0.0f;;
}
prior_lbv=0;
prior_ubv=63;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_sum[prior_t2] = 0.0f;;
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=63;prior_t3++) {
    prior_lbv=0;
    prior_ubv=287;


    for (prior_t4=prior_lbv;prior_t4<=prior_ubv;prior_t4++) {
      O[prior_t2][prior_t3][prior_t4] = bias[prior_t3];;
    }
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=63;prior_t3++) {
    for (prior_t4=0;prior_t4<=63;prior_t4++) {
      for (prior_t5=2*prior_t4;prior_t5<=2*prior_t4+2;prior_t5++) {
        for (prior_t6=2*prior_t4+2*prior_t5;prior_t6<=2*prior_t4+2*prior_t5+2;prior_t6++) {
          prior_lbv=0;
          prior_ubv=287;


          for (prior_t7=prior_lbv;prior_t7<=prior_ubv;prior_t7++) {
            O[prior_t2][prior_t3][prior_t7] += (I[prior_t2][prior_t4][-36 * prior_t4 + 18 * prior_t5 + (-2*prior_t4-2*prior_t5+prior_t6) + prior_t7] * W[prior_t3][prior_t4][-2 * prior_t4 + prior_t5][(-2*prior_t4-2*prior_t5+prior_t6)]);;
          }
        }
      }
    }
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=63;prior_t3++) {
    prior_lbv=0;
    prior_ubv=287;


    for (prior_t4=prior_lbv;prior_t4<=prior_ubv;prior_t4++) {
      R[prior_t2][prior_t3][prior_t4] = ((O[prior_t2][prior_t3][prior_t4] > 0.0f) ? O[prior_t2][prior_t3][prior_t4] : 0.0f);;
    }
  }
}
for (prior_t2=0;prior_t2<=63;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=15*prior_t3;prior_t4<=15*prior_t3+15;prior_t4++) {
      for (prior_t5=15*prior_t3+15*prior_t4;prior_t5<=15*prior_t3+15*prior_t4+15;prior_t5++) {
        bn_sum[prior_t2] += R[prior_t3][prior_t2][18 * (-15*prior_t3+prior_t4) + (-15*prior_t3-15*prior_t4+prior_t5)];;
      }
    }
  }
}
prior_lbv=0;
prior_ubv=63;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_mean[prior_t2] = (bn_sum[prior_t2] * (1.0f / 8192));;
}
prior_lbv=0;
prior_ubv=63;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_running_mean[prior_t2] = (((1.0f - 0.1f) * bn_running_mean[prior_t2]) + (0.1f * bn_mean[prior_t2]));;
}
for (prior_t2=0;prior_t2<=63;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=15*prior_t3;prior_t4<=15*prior_t3+15;prior_t4++) {
      for (prior_t5=15*prior_t3+15*prior_t4;prior_t5<=15*prior_t3+15*prior_t4+15;prior_t5++) {
        bn_sqsum[prior_t2] += ((R[prior_t3][prior_t2][18 * (-15*prior_t3+prior_t4) + (-15*prior_t3-15*prior_t4+prior_t5)] - bn_mean[prior_t2]) * (R[prior_t3][prior_t2][18 * (-15*prior_t3+prior_t4) + (-15*prior_t3-15*prior_t4+prior_t5)] - bn_mean[prior_t2]));;
      }
    }
  }
}
prior_lbv=0;
prior_ubv=63;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_var[prior_t2] = (bn_sqsum[prior_t2] * (1.0f / 8192));;
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  prior_lbv=0;
  prior_ubv=63;


  for (prior_t3=prior_lbv;prior_t3<=prior_ubv;prior_t3++) {
    bn_invstd[prior_t2][prior_t3] = (1.0f / sqrtf(bn_var[prior_t3] + 0.00001));;
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=63;prior_t3++) {
    for (prior_t4=0;prior_t4<=15;prior_t4++) {
      prior_lbv=0;
      prior_ubv=15;


      for (prior_t5=prior_lbv;prior_t5<=prior_ubv;prior_t5++) {
        Xnorm[prior_t2][prior_t3][prior_t4][prior_t5] = ((R[prior_t2][prior_t3][18 * prior_t4 + prior_t5] - bn_mean[prior_t3]) * bn_invstd[prior_t2][prior_t3]);;
      }
    }
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=63;prior_t3++) {
    for (prior_t4=0;prior_t4<=15;prior_t4++) {
      prior_lbv=0;
      prior_ubv=15;


      for (prior_t5=prior_lbv;prior_t5<=prior_ubv;prior_t5++) {
        Y[prior_t2][prior_t3][prior_t4][prior_t5] = ((bn_gamma[prior_t3] * Xnorm[prior_t2][prior_t3][prior_t4][prior_t5]) + bn_beta[prior_t3]);;
      }
    }
  }
}
prior_lbv=0;
prior_ubv=63;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_running_var[prior_t2] = (((1.0f - 0.1f) * bn_running_var[prior_t2]) + (0.1f * (bn_var[prior_t2] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
}


#pragma endscop
}

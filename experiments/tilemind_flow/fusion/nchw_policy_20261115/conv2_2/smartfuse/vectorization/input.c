/* Actual prior fused forward+ReLU output, then training BN in one SCoP.
 * FC1 uses BN5 over batch only, S=1; convolutions use spatial BN.
 * No tiling, unrolling or RVV generation. All intermediate outputs retained.
 */
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
void forward_relu_bn(void) {
  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26, orig_t27, orig_t28;
 register int orig_lbv, orig_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9;
 register int prior_lbv, prior_ubv;
#pragma scop







prior_lbv=0;
prior_ubv=63;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_sqsum[prior_t2] = 0.0f;;
  bn_sum[prior_t2] = 0.0f;;
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=63;prior_t3++) {
    for (prior_t4=0;prior_t4<=15;prior_t4++) {
      prior_lbv=0;
      prior_ubv=15;


      for (prior_t5=prior_lbv;prior_t5<=prior_ubv;prior_t5++) {
        O[prior_t2][prior_t3][prior_t4][prior_t5] = bias[prior_t3];;
      }
    }
  }
}
for (prior_t2=0;prior_t2<=31;prior_t2++) {
  for (prior_t3=0;prior_t3<=63;prior_t3++) {
    for (prior_t4=0;prior_t4<=15;prior_t4++) {
      for (prior_t5=0;prior_t5<=63;prior_t5++) {
        for (prior_t6=2*prior_t5;prior_t6<=2*prior_t5+2;prior_t6++) {
          for (prior_t7=2*prior_t5+2*prior_t6;prior_t7<=2*prior_t5+2*prior_t6+2;prior_t7++) {
            prior_lbv=0;
            prior_ubv=15;


            for (prior_t8=prior_lbv;prior_t8<=prior_ubv;prior_t8++) {
              O[prior_t2][prior_t3][prior_t4][prior_t8] += (I[prior_t2][prior_t5][prior_t4 - 2 * prior_t5 + prior_t6][-2 * prior_t5 - 2 * prior_t6 + prior_t7 + prior_t8] * W[prior_t3][prior_t5][-2 * prior_t5 + prior_t6][-2 * prior_t5 - 2 * prior_t6 + prior_t7]);;
            }
          }
        }
      }
    }
  }
}
for (prior_t2=0;prior_t2<=63;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=15*prior_t3;prior_t4<=15*prior_t3+15;prior_t4++) {
      for (prior_t5=0;prior_t5<=15;prior_t5++) {
        R[prior_t3][prior_t2][(-15*prior_t3+prior_t4)][prior_t5] = ((O[prior_t3][prior_t2][(-15*prior_t3+prior_t4)][prior_t5] > 0.0f) ? O[prior_t3][prior_t2][(-15*prior_t3+prior_t4)][prior_t5] : 0.0f);;
        bn_sum[prior_t2] += R[prior_t3][prior_t2][(-15*prior_t3+prior_t4)][prior_t5];;
      }
    }
  }
}
prior_lbv=0;
prior_ubv=63;


for (prior_t2=prior_lbv;prior_t2<=prior_ubv;prior_t2++) {
  bn_mean[prior_t2] = (bn_sum[prior_t2] * (1.0f / 8192));;
  bn_running_mean[prior_t2] = (((1.0f - 0.1f) * bn_running_mean[prior_t2]) + (0.1f * bn_mean[prior_t2]));;
}
for (prior_t2=0;prior_t2<=63;prior_t2++) {
  for (prior_t3=0;prior_t3<=31;prior_t3++) {
    for (prior_t4=15*prior_t3;prior_t4<=15*prior_t3+15;prior_t4++) {
      for (prior_t5=0;prior_t5<=15;prior_t5++) {
        bn_sqsum[prior_t2] += ((R[prior_t3][prior_t2][(-15*prior_t3+prior_t4)][prior_t5] - bn_mean[prior_t2]) * (R[prior_t3][prior_t2][(-15*prior_t3+prior_t4)][prior_t5] - bn_mean[prior_t2]));;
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
        Xnorm[prior_t2][prior_t3][prior_t4][prior_t5] = ((R[prior_t2][prior_t3][prior_t4][prior_t5] - bn_mean[prior_t3]) * bn_invstd[prior_t2][prior_t3]);;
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

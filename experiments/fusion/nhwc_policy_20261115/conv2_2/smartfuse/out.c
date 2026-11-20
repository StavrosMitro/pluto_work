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
float I[32][18][18][64],W[3][3][64][64],bias[64],O[32][16][16][64],R[32][16][16][64];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][16][16][64],Y[32][16][16][64];
void forward_relu_bn(void) {

  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26;
 register int orig_lbv, orig_ubv;

  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_sqsum[t2] = 0.0f;;
  bn_sum[t2] = 0.0f;;
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=15;t3++) {
    for (t4=0;t4<=15;t4++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[t2][t3][t4][t5] = bias[t5];;
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=15;t3++) {
    for (t4=0;t4<=15;t4++) {
      for (t5=0;t5<=2;t5++) {
        for (t6=0;t6<=63;t6++) {
          for (t7=2*t5;t7<=2*t5+2;t7++) {
            for (t8=0;t8<=63;t8++) {
              O[t2][t3][t4][t6] += (I[t2][t3 + t5][t4 - 2 * t5 + t7][t8] * W[t5][-2 * t5 + t7][t8][t6]);;
            }
          }
        }
      }
    }
  }
}
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=31;t3++) {
    for (t4=15*t3;t4<=15*t3+15;t4++) {
      for (t5=0;t5<=15;t5++) {
        R[t3][(-15*t3+t4)][t5][t2] = ((O[t3][(-15*t3+t4)][t5][t2] > 0.0f) ? O[t3][(-15*t3+t4)][t5][t2] : 0.0f);;
        bn_sum[t2] += R[t3][(-15*t3+t4)][t5][t2];;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_mean[t2] = (bn_sum[t2] * (1.0f / 8192));;
  bn_running_mean[t2] = (((1.0f - 0.1f) * bn_running_mean[t2]) + (0.1f * bn_mean[t2]));;
}
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=31;t3++) {
    for (t4=15*t3;t4<=15*t3+15;t4++) {
      for (t5=0;t5<=15;t5++) {
        bn_sqsum[t2] += ((R[t3][(-15*t3+t4)][t5][t2] - bn_mean[t2]) * (R[t3][(-15*t3+t4)][t5][t2] - bn_mean[t2]));;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_var[t2] = (bn_sqsum[t2] * (1.0f / 8192));;
}
for (t2=0;t2<=31;t2++) {
  lbv=0;
  ubv=63;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    bn_invstd[t2][t3] = (1.0f / sqrtf(bn_var[t3] + 0.00001));;
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=15;t3++) {
    for (t4=0;t4<=15;t4++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        Xnorm[t2][t3][t4][t5] = ((R[t2][t3][t4][t5] - bn_mean[t5]) * bn_invstd[t2][t5]);;
        Y[t2][t3][t4][t5] = ((bn_gamma[t5] * Xnorm[t2][t3][t4][t5]) + bn_beta[t5]);;
      }
    }
  }
}
lbv=0;
ubv=63;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  bn_running_var[t2] = (((1.0f - 0.1f) * bn_running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
}
}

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
  for (t3=0;t3<=63;t3++) {
    for (t4=0;t4<=15;t4++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[t2][t3][t4][t5] = bias[t3];;
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=63;t3++) {
    for (t4=0;t4<=15;t4++) {
      for (t5=0;t5<=63;t5++) {
        for (t6=2*t5;t6<=2*t5+2;t6++) {
          for (t7=2*t5+2*t6;t7<=2*t5+2*t6+2;t7++) {
            lbv=0;
            ubv=15;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t2][t3][t4][t8] += (I[t2][t5][t4 - 2 * t5 + t6][-2 * t5 - 2 * t6 + t7 + t8] * W[t3][t5][-2 * t5 + t6][-2 * t5 - 2 * t6 + t7]);;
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
        R[t3][t2][(-15*t3+t4)][t5] = ((O[t3][t2][(-15*t3+t4)][t5] > 0.0f) ? O[t3][t2][(-15*t3+t4)][t5] : 0.0f);;
        bn_sum[t2] += R[t3][t2][(-15*t3+t4)][t5];;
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
        bn_sqsum[t2] += ((R[t3][t2][(-15*t3+t4)][t5] - bn_mean[t2]) * (R[t3][t2][(-15*t3+t4)][t5] - bn_mean[t2]));;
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
  for (t3=0;t3<=63;t3++) {
    for (t4=0;t4<=15;t4++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        Xnorm[t2][t3][t4][t5] = ((R[t2][t3][t4][t5] - bn_mean[t3]) * bn_invstd[t2][t3]);;
        Y[t2][t3][t4][t5] = ((bn_gamma[t3] * Xnorm[t2][t3][t4][t5]) + bn_beta[t3]);;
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

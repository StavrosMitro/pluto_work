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
float P[32][8][8][64];
int PoolIdx[32][8][8][64];
void forward_relu_bn_pool(void) {
/* Independently fused conv+ReLU: retained unchanged. */
{



  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26;
 register int orig_lbv, orig_ubv;


  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=15;t2++) {
    for (t3=0;t3<=15;t3++) {
      for (t4=0;t4<=63;t4++) {
        O[t1][t2][t3][t4] = bias[t4];;
        for (t5=0;t5<=2;t5++) {
          for (t6=2*t5;t6<=2*t5+2;t6++) {
            for (t8=0;t8<=63;t8++) {
              O[t1][t2][t3][t4] += (I[t1][t2 + t5][t3 - 2 * t5 + t6][t8] * W[t5][-2 * t5 + t6][t8][t4]);;
            }
          }
        }
        R[t1][t2][t3][t4] = ((O[t1][t2][t3][t4] > 0.0f) ? O[t1][t2][t3][t4] : 0.0f);;
      }
    }
  }
}

}
/* Only this BN+pool region participates in the new fusion. */
{

  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=63;t1++) {
  bn_sqsum[t1] = 0.0f;;
  bn_sum[t1] = 0.0f;;
  for (t2=0;t2<=31;t2++) {
    for (t3=0;t3<=15;t3++) {
      for (t4=0;t4<=15;t4++) {
        bn_sum[t1] += R[t2][t3][t4][t1];;
      }
    }
  }
  bn_mean[t1] = (bn_sum[t1] * (1.0f / 8192));;
  bn_running_mean[t1] = (((1.0f - 0.1f) * bn_running_mean[t1]) + (0.1f * bn_mean[t1]));;
  for (t2=31;t2<=62;t2++) {
    for (t3=15;t3<=30;t3++) {
      for (t4=15;t4<=30;t4++) {
        bn_sqsum[t1] += ((R[(t2-31)][(t3-15)][(t4-15)][t1] - bn_mean[t1]) * (R[(t2-31)][(t3-15)][(t4-15)][t1] - bn_mean[t1]));;
      }
    }
  }
  bn_var[t1] = (bn_sqsum[t1] * (1.0f / 8192));;
  bn_invstd[0][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  Xnorm[0][0][0][t1] = ((R[0][0][0][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
  Y[0][0][0][t1] = ((bn_gamma[t1] * Xnorm[0][0][0][t1]) + bn_beta[t1]);;
  bn_running_var[t1] = (((1.0f - 0.1f) * bn_running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (t4=31;t4<=45;t4++) {
    Xnorm[0][0][(t4-30)][t1] = ((R[0][0][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
    Y[0][0][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[0][0][(t4-30)][t1]) + bn_beta[t1]);;
  }
  for (t3=31;t3<=37;t3++) {
    for (t4=30;t4<=45;t4++) {
      Xnorm[0][(t3-30)][(t4-30)][t1] = ((R[0][(t3-30)][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
      Y[0][(t3-30)][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[0][(t3-30)][(t4-30)][t1]) + bn_beta[t1]);;
    }
  }
  for (t3=38;t3<=45;t3++) {
    for (t4=30;t4<=37;t4++) {
      Xnorm[0][(t3-30)][(t4-30)][t1] = ((R[0][(t3-30)][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
      Y[0][(t3-30)][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[0][(t3-30)][(t4-30)][t1]) + bn_beta[t1]);;
    }
    for (t4=38;t4<=45;t4++) {
      Xnorm[0][(t3-30)][(t4-30)][t1] = ((R[0][(t3-30)][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
      Y[0][(t3-30)][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[0][(t3-30)][(t4-30)][t1]) + bn_beta[t1]);;
      PoolIdx[0][(t3-38)][(t4-38)][t1] = ((((Y[0][2 * (t3-38)][2 * (t4-38)][t1] >= Y[0][2 * (t3-38) + 1][2 * (t4-38)][t1]) && (Y[0][2 * (t3-38)][2 * (t4-38)][t1] >= Y[0][2 * (t3-38)][2 * (t4-38) + 1][t1])) && (Y[0][2 * (t3-38)][2 * (t4-38)][t1] >= Y[0][2 * (t3-38) + 1][2 * (t4-38) + 1][t1])) ? 0 : (((Y[0][2 * (t3-38) + 1][2 * (t4-38)][t1] >= Y[0][2 * (t3-38)][2 * (t4-38) + 1][t1]) && (Y[0][2 * (t3-38) + 1][2 * (t4-38)][t1] >= Y[0][2 * (t3-38) + 1][2 * (t4-38) + 1][t1])) ? 2 : ((Y[0][2 * (t3-38)][2 * (t4-38) + 1][t1] >= Y[0][2 * (t3-38) + 1][2 * (t4-38) + 1][t1]) ? 1 : 3)));;
      P[0][(t3-38)][(t4-38)][t1] = ((((Y[0][2 * (t3-38)][2 * (t4-38)][t1] >= Y[0][2 * (t3-38) + 1][2 * (t4-38)][t1]) ? Y[0][2 * (t3-38)][2 * (t4-38)][t1] : Y[0][2 * (t3-38) + 1][2 * (t4-38)][t1]) >= ((Y[0][2 * (t3-38)][2 * (t4-38) + 1][t1] >= Y[0][2 * (t3-38) + 1][2 * (t4-38) + 1][t1]) ? Y[0][2 * (t3-38)][2 * (t4-38) + 1][t1] : Y[0][2 * (t3-38) + 1][2 * (t4-38) + 1][t1])) ? ((Y[0][2 * (t3-38)][2 * (t4-38)][t1] >= Y[0][2 * (t3-38) + 1][2 * (t4-38)][t1]) ? Y[0][2 * (t3-38)][2 * (t4-38)][t1] : Y[0][2 * (t3-38) + 1][2 * (t4-38)][t1]) : ((Y[0][2 * (t3-38)][2 * (t4-38) + 1][t1] >= Y[0][2 * (t3-38) + 1][2 * (t4-38) + 1][t1]) ? Y[0][2 * (t3-38)][2 * (t4-38) + 1][t1] : Y[0][2 * (t3-38) + 1][2 * (t4-38) + 1][t1]));;
    }
  }
  for (t2=63;t2<=93;t2++) {
    bn_invstd[(t2-62)][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
    for (t3=30;t3<=37;t3++) {
      for (t4=30;t4<=45;t4++) {
        Xnorm[(t2-62)][(t3-30)][(t4-30)][t1] = ((R[(t2-62)][(t3-30)][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[(t2-62)][t1]);;
        Y[(t2-62)][(t3-30)][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[(t2-62)][(t3-30)][(t4-30)][t1]) + bn_beta[t1]);;
      }
    }
    for (t3=38;t3<=45;t3++) {
      for (t4=30;t4<=37;t4++) {
        Xnorm[(t2-62)][(t3-30)][(t4-30)][t1] = ((R[(t2-62)][(t3-30)][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[(t2-62)][t1]);;
        Y[(t2-62)][(t3-30)][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[(t2-62)][(t3-30)][(t4-30)][t1]) + bn_beta[t1]);;
      }
      for (t4=38;t4<=45;t4++) {
        Xnorm[(t2-62)][(t3-30)][(t4-30)][t1] = ((R[(t2-62)][(t3-30)][(t4-30)][t1] - bn_mean[t1]) * bn_invstd[(t2-62)][t1]);;
        Y[(t2-62)][(t3-30)][(t4-30)][t1] = ((bn_gamma[t1] * Xnorm[(t2-62)][(t3-30)][(t4-30)][t1]) + bn_beta[t1]);;
        PoolIdx[(t2-62)][(t3-38)][(t4-38)][t1] = ((((Y[(t2-62)][2 * (t3-38)][2 * (t4-38)][t1] >= Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38)][t1]) && (Y[(t2-62)][2 * (t3-38)][2 * (t4-38)][t1] >= Y[(t2-62)][2 * (t3-38)][2 * (t4-38) + 1][t1])) && (Y[(t2-62)][2 * (t3-38)][2 * (t4-38)][t1] >= Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38) + 1][t1])) ? 0 : (((Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38)][t1] >= Y[(t2-62)][2 * (t3-38)][2 * (t4-38) + 1][t1]) && (Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38)][t1] >= Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38) + 1][t1])) ? 2 : ((Y[(t2-62)][2 * (t3-38)][2 * (t4-38) + 1][t1] >= Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38) + 1][t1]) ? 1 : 3)));;
        P[(t2-62)][(t3-38)][(t4-38)][t1] = ((((Y[(t2-62)][2 * (t3-38)][2 * (t4-38)][t1] >= Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38)][t1]) ? Y[(t2-62)][2 * (t3-38)][2 * (t4-38)][t1] : Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38)][t1]) >= ((Y[(t2-62)][2 * (t3-38)][2 * (t4-38) + 1][t1] >= Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38) + 1][t1]) ? Y[(t2-62)][2 * (t3-38)][2 * (t4-38) + 1][t1] : Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38) + 1][t1])) ? ((Y[(t2-62)][2 * (t3-38)][2 * (t4-38)][t1] >= Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38)][t1]) ? Y[(t2-62)][2 * (t3-38)][2 * (t4-38)][t1] : Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38)][t1]) : ((Y[(t2-62)][2 * (t3-38)][2 * (t4-38) + 1][t1] >= Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38) + 1][t1]) ? Y[(t2-62)][2 * (t3-38)][2 * (t4-38) + 1][t1] : Y[(t2-62)][2 * (t3-38) + 1][2 * (t4-38) + 1][t1]));;
      }
    }
  }
}

}
}

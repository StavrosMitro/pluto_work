/* Actual prior fused forward+ReLU output, then training BN in one SCoP.
 * FC1 uses BN5 over batch only, S=1; convolutions use spatial BN.
 * No tiling, unrolling or RVV generation. All intermediate outputs retained.
 */
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* FC1 forward + ReLU: bias seed, complete reduction, then SELECT.
 * Separate O (preactivation) and R (ReLU result), no tiling/unrolling.
 */
float I[32][4096], W[4096][512], bias[512], O[32][512], R[32][512];
float bn_mean[512],bn_var[512],bn_gamma[512],bn_beta[512],bn_running_mean[512],bn_running_var[512];
float bn_sum[512],bn_sqsum[512],bn_invstd[32][512],Xnorm[32][512],Y[32][512];
void forward_relu_bn(void) {
#pragma scop


  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12;
 register int orig_lbv, orig_ubv;

  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=511;t1++) {
  bn_sqsum[t1] = 0.0f;;
  bn_sum[t1] = 0.0f;;
  for (t2=0;t2<=31;t2++) {
    O[t2][t1] = bias[t1];;
    for (t4=0;t4<=4095;t4++) {
      O[t2][t1] += (I[t2][t4] * W[t4][t1]);;
    }
    R[t2][t1] = ((O[t2][t1] > 0.0f) ? O[t2][t1] : 0.0f);;
    bn_sum[t1] += R[t2][t1];;
  }
  bn_mean[t1] = (bn_sum[t1] * (1.0f / 32));;
  bn_running_mean[t1] = (((1.0f - 0.1f) * bn_running_mean[t1]) + (0.1f * bn_mean[t1]));;
  for (t2=31;t2<=62;t2++) {
    bn_sqsum[t1] += ((R[(t2-31)][t1] - bn_mean[t1]) * (R[(t2-31)][t1] - bn_mean[t1]));;
  }
  bn_var[t1] = (bn_sqsum[t1] * (1.0f / 32));;
  bn_invstd[0][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  Xnorm[0][t1] = ((R[0][t1] - bn_mean[t1]) * bn_invstd[0][t1]);;
  Y[0][t1] = ((bn_gamma[t1] * Xnorm[0][t1]) + bn_beta[t1]);;
  bn_running_var[t1] = (((1.0f - 0.1f) * bn_running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 32) / (((float) 32) - 1.0f)))));;
  for (t2=63;t2<=93;t2++) {
    bn_invstd[(t2-62)][t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
    Xnorm[(t2-62)][t1] = ((R[(t2-62)][t1] - bn_mean[t1]) * bn_invstd[(t2-62)][t1]);;
    Y[(t2-62)][t1] = ((bn_gamma[t1] * Xnorm[(t2-62)][t1]) + bn_beta[t1]);;
  }
}

#pragma endscop
}

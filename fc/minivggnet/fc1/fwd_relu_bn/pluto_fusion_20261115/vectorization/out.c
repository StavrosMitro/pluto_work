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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  bn_sqsum[t11] = 0.0f;;
}
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  bn_sum[t11] = 0.0f;;
}
for (t8=0;t8<=31;t8++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    O[t8][t11] = bias[t11];;
  }
  for (t10=0;t10<=4095;t10++) {
    lbv=0;
    ubv=511;
#pragma ivdep
#pragma vector always
    for (t11=lbv;t11<=ubv;t11++) {
      O[t8][t11] += (I[t8][t10] * W[t10][t11]);;
    }
  }
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    R[t8][t11] = ((O[t8][t11] > 0.0f) ? O[t8][t11] : 0.0f);;
  }
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    bn_sum[t11] += R[t8][t11];;
  }
}
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  bn_mean[t11] = (bn_sum[t11] * (1.0f / 32));;
}
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  bn_running_mean[t11] = (((1.0f - 0.1f) * bn_running_mean[t11]) + (0.1f * bn_mean[t11]));;
}
for (t8=31;t8<=62;t8++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    bn_sqsum[t11] += ((R[t8 - 31][t11] - bn_mean[t11]) * (R[t8 - 31][t11] - bn_mean[t11]));;
  }
}
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  bn_var[t11] = (bn_sqsum[t11] * (1.0f / 32));;
}
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  bn_invstd[0][t11] = (1.0f / sqrtf(bn_var[t11] + 0.00001));;
}
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  Xnorm[0][t11] = ((R[0][t11] - bn_mean[t11]) * bn_invstd[0][t11]);;
}
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  Y[0][t11] = ((bn_gamma[t11] * Xnorm[0][t11]) + bn_beta[t11]);;
}
lbv=0;
ubv=511;
#pragma ivdep
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  bn_running_var[t11] = (((1.0f - 0.1f) * bn_running_var[t11]) + (0.1f * (bn_var[t11] * (((float) 32) / (((float) 32) - 1.0f)))));;
}
for (t8=63;t8<=93;t8++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    bn_invstd[t8 - 62][t11] = (1.0f / sqrtf(bn_var[t11] + 0.00001));;
  }
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    Xnorm[t8 - 62][t11] = ((R[t8 - 62][t11] - bn_mean[t11]) * bn_invstd[t8 - 62][t11]);;
  }
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t11=lbv;t11<=ubv;t11++) {
    Y[t8 - 62][t11] = ((bn_gamma[t11] * Xnorm[t8 - 62][t11]) + bn_beta[t11]);;
  }
}
}

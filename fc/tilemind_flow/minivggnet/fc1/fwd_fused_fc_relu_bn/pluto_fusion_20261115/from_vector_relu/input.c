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

  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12;
 register int orig_lbv, orig_ubv;

#pragma scop
for (orig_t7=0;orig_t7<=31;orig_t7++) {
  orig_lbv=0;
  orig_ubv=511;
#pragma ivdep
#pragma vector always
  for (orig_t11=orig_lbv;orig_t11<=orig_ubv;orig_t11++) {
    O[orig_t7][orig_t11] = bias[orig_t11];;
  }
  for (orig_t10=0;orig_t10<=4095;orig_t10++) {
    orig_lbv=0;
    orig_ubv=511;
#pragma ivdep
#pragma vector always
    for (orig_t11=orig_lbv;orig_t11<=orig_ubv;orig_t11++) {
      O[orig_t7][orig_t11] += (I[orig_t7][orig_t10] * W[orig_t10][orig_t11]);;
    }
  }
  orig_lbv=0;
  orig_ubv=511;
#pragma ivdep
#pragma vector always
  for (orig_t11=orig_lbv;orig_t11<=orig_ubv;orig_t11++) {
    R[orig_t7][orig_t11] = ((O[orig_t7][orig_t11] > 0.0f) ? O[orig_t7][orig_t11] : 0.0f);;
  }
}

for(int k=0;k<512;k++) {
  bn_sum[k]=0.0f;
  for(int n=0;n<32;n++)
    bn_sum[k]+=R[n][k];
  bn_mean[k]=bn_sum[k]*(1.0f/32);
  bn_sqsum[k]=0.0f;
  for(int n=0;n<32;n++)
    bn_sqsum[k]+=(R[n][k]-bn_mean[k])*(R[n][k]-bn_mean[k]);
  bn_var[k]=bn_sqsum[k]*(1.0f/32);
}
for(int k=0;k<512;k++) {
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)32/((float)32-1.0f)));
}
for(int n=0;n<32;n++) for(int k=0;k<512;k++) {
 bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
 Xnorm[n][k]=(R[n][k]-bn_mean[k])*bn_invstd[n][k];
Y[n][k]=bn_gamma[k]*Xnorm[n][k]+bn_beta[k];
}
#pragma endscop
}

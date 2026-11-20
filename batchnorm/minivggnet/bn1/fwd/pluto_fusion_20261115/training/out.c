#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Pluto-friendly shaped arrays, adapted from the user's scalar BN forward.
 * B32 C32 S1024 (MiniVGGNet BN1/BN2 NCHW). No explicit double stats branch.
 * Temporaries are explicit array assignments because this stock PET/Pluto
 * drops block-local scalar computations. Distinct arrays, FP32 reductions.
 * EPSILON keeps the original header literal 0.00001.
 */
float sqrtf(float);
float input[32][32][1024], output[32][32][1024], x_norm[32][32][1024];
float avg[32], variance[32], bn_gamma[32], beta[32];
float running_mean[32], running_var[32];
float sum[32], variance_sum[32], inv_std[32][32];
void batch_norm_training_fp32(void)
{
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  variance_sum[t1] = 0.0f;;
  sum[t1] = 0.0f;;
  for (t2=0;t2<=31;t2++) {
    for (t4=0;t4<=1023;t4++) {
      sum[t1] += input[t2][t1][t4];;
    }
  }
  avg[t1] = (sum[t1] * (1.0f / (32 * 1024)));;
  running_mean[t1] = (((1.0f - 0.1f) * running_mean[t1]) + (0.1f * avg[t1]));;
  for (t2=31;t2<=62;t2++) {
    for (t4=0;t4<=1023;t4++) {
      variance_sum[t1] += ((input[(t2-31)][t1][t4] - avg[t1]) * (input[(t2-31)][t1][t4] - avg[t1]));;
    }
  }
  variance[t1] = (variance_sum[t1] * (1.0f / (32 * 1024)));;
  inv_std[0][t1] = (1.0f / sqrtf(variance[t1] + 0.00001));;
  lbv=0;
  ubv=1023;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    x_norm[0][t1][t4] = ((input[0][t1][t4] - avg[t1]) * inv_std[0][t1]);;
    output[0][t1][t4] = ((bn_gamma[t1] * x_norm[0][t1][t4]) + beta[t1]);;
  }
  running_var[t1] = (((1.0f - 0.1f) * running_var[t1]) + (0.1f * (variance[t1] * (((float) (32 * 1024)) / (((float) (32 * 1024)) - 1.0f)))));;
  for (t2=63;t2<=93;t2++) {
    inv_std[(t2-62)][t1] = (1.0f / sqrtf(variance[t1] + 0.00001));;
    lbv=0;
    ubv=1023;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      x_norm[(t2-62)][t1][t4] = ((input[(t2-62)][t1][t4] - avg[t1]) * inv_std[(t2-62)][t1]);;
      output[(t2-62)][t1][t4] = ((bn_gamma[t1] * x_norm[(t2-62)][t1][t4]) + beta[t1]);;
    }
  }
}
}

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
void batch_norm_inference_fp32(void)
{
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=31;t2++) {
    inv_std[t1][t2] = (1.0f / sqrtf(running_var[t2] + 0.00001));;
    lbv=0;
    ubv=1023;
#pragma ivdep
#pragma vector always
    for (t3=lbv;t3<=ubv;t3++) {
      output[t1][t2][t3] = (((bn_gamma[t2] * (input[t1][t2][t3] - running_mean[t2])) * inv_std[t1][t2]) + beta[t2]);;
    }
  }
}
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Scalar inference from the user's pasted BN function, BN1/BN2 NCHW B32 C32 S1024.
 * Frozen running stats; x_norm must remain untouched. No OpenMP or tiling.
 */
float sqrtf(float);
float input[32][32][1024], output[32][32][1024], x_norm[32][32][1024];
float avg[32], variance[32], gamma[32], beta[32];
float running_mean[32], running_var[32];
void batch_norm_inference_fp32(void)
{
  int t1, t2, t3;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=31;t2++) {
    lbv=0;
    ubv=1023;
#pragma ivdep
#pragma vector always
    for (t3=lbv;t3<=ubv;t3++) {
      output[t1][t2][t3] = (((g * (input[t1][t2][t3] - mean)) * inv_std) + b);;
    }
  }
}
}

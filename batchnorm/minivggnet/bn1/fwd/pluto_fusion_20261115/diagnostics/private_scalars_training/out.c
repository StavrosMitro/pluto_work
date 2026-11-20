#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Scalar training forward from the user's pasted BN function, no double branch.
 * BN1/BN2 NCHW: B=32, C=32, spatial S=32*32. Buffers are distinct.
 * op-> fields become shaped global arrays; arithmetic/reduction order retained.
 * EPSILON retains the network header's literal (0.00001); only the explicit
 * BN_ACC_DOUBLE statistics branch is removed. No OpenMP in this Pluto probe.
 */
float sqrtf(float);
float input[32][32][1024], output[32][32][1024], x_norm[32][32][1024];
float avg[32], variance[32], gamma[32], beta[32];
float running_mean[32], running_var[32];
void batch_norm_training_fp32(void)
{
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  variance[t1] = (v * factor);;
  avg[t1] = a;;
  running_var[t1] = (((1.0f - 0.1f) * running_var[t1]) + (0.1f * (variance[t1] * bessel)));;
  x_norm[0][t1][0] = ((input[0][t1][0] - avg[t1]) * inv_std);;
  output[0][t1][0] = ((gamma[t1] * x_norm[0][t1][0]) + beta[t1]);;
  running_mean[t1] = (((1.0f - 0.1f) * running_mean[t1]) + (0.1f * avg[t1]));;
  lbv=1;
  ubv=1023;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    x_norm[0][t1][t3] = ((input[0][t1][t3] - avg[t1]) * inv_std);;
    output[0][t1][t3] = ((gamma[t1] * x_norm[0][t1][t3]) + beta[t1]);;
  }
  for (t2=1;t2<=31;t2++) {
    lbv=0;
    ubv=1023;
#pragma ivdep
#pragma vector always
    for (t3=lbv;t3<=ubv;t3++) {
      x_norm[t2][t1][t3] = ((input[t2][t1][t3] - avg[t1]) * inv_std);;
      output[t2][t1][t3] = ((gamma[t1] * x_norm[t2][t1][t3]) + beta[t1]);;
    }
  }
}
}

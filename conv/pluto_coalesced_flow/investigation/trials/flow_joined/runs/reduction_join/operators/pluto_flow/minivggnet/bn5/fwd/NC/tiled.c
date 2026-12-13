#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

#define N 32
#define C 512
#define S 1
#define M (N * S)

void kernel(const float input[restrict N][C], float output[restrict N][C], float x_norm[restrict N][C],
            const float gamma[restrict C], const float beta[restrict C],
            float mean[restrict C], float variance[restrict C],
            float running_mean[restrict C], float running_var[restrict C],
            float sum[restrict C], float sq[restrict C], float inv[restrict C])
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    sq[t4] = 0.0f;;
    sum[t4] = 0.0f;;
    sum[t4] += input[0][t4];;
  }
  for (t3=1;t3<=30;t3++) {
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      sum[t4] += input[t3][t4];;
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    sum[t4] += input[31][t4];;
    mean[t4] = (sum[t4] * (1.0f / (32 * 1)));;
    running_mean[t4] = (((1.0f - 0.1f) * running_mean[t4]) + (0.1f * mean[t4]));;
    sq[t4] += ((input[0][t4] - mean[t4]) * (input[0][t4] - mean[t4]));;
  }
  for (t3=32;t3<=61;t3++) {
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      sq[t4] += ((input[(t3-31)][t4] - mean[t4]) * (input[(t3-31)][t4] - mean[t4]));;
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    sq[t4] += ((input[31][t4] - mean[t4]) * (input[31][t4] - mean[t4]));;
    variance[t4] = (sq[t4] * (1.0f / (32 * 1)));;
    inv[t4] = (1.0f / sqrtf(variance[t4] + 1.0e-5f));;
    x_norm[0][t4] = ((input[0][t4] - mean[t4]) * inv[t4]);;
    output[0][t4] = ((gamma[t4] * x_norm[0][t4]) + beta[t4]);;
    running_var[t4] = (((1.0f - 0.1f) * running_var[t4]) + (0.1f * (variance[t4] * (((float) (32 * 1)) / ((32 * 1) - 1)))));;
  }
  for (t3=63;t3<=93;t3++) {
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      x_norm[(t3-62)][t4] = ((input[(t3-62)][t4] - mean[t4]) * inv[t4]);;
      output[(t3-62)][t4] = ((gamma[t4] * x_norm[(t3-62)][t4]) + beta[t4]);;
    }
  }
}
}

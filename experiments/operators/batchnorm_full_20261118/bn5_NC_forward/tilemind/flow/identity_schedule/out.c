#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

#include <math.h>
#include <stddef.h>
void kernel(const float input[restrict 32][512], float output[restrict 32][512],
            float x_norm[restrict 32][512], const float gamma[restrict 512],
            const float beta[restrict 512], float mean[restrict 512],
            float variance[restrict 512], float running_mean[restrict 512],
            float running_var[restrict 512], float sum[restrict 512],
            float sq[restrict 512], float inv[restrict 512]) {
  int s1, s2, s3, s4, s5, s6;
  register int l0, u0;
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=511;t2++) {
  sq[t2] = 0.0f;;
  sum[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    sum[t2] += input[t4][t2];;
  }
  mean[t2] = (sum[t2] * (1.0f / 32.0f));;
  running_mean[t2] = (((1.0f - 0.1f) * running_mean[t2]) + (0.1f * mean[t2]));;
  for (t4=31;t4<=62;t4++) {
    sq[t2] += ((input[t4 - 31][t2] - mean[t2]) * (input[t4 - 31][t2] - mean[t2]));;
  }
  variance[t2] = (sq[t2] * (1.0f / 32.0f));;
  inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
  x_norm[0][t2] = ((input[0][t2] - mean[t2]) * inv[t2]);;
  output[0][t2] = ((gamma[t2] * x_norm[0][t2]) + beta[t2]);;
  running_var[t2] = (((1.0f - 0.1f) * running_var[t2]) + (0.1f * (variance[t2] * (32.0f / 31.0f))));;
  for (t4=63;t4<=93;t4++) {
    inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
    x_norm[t4 - 62][t2] = ((input[t4 - 62][t2] - mean[t2]) * inv[t2]);;
    output[t4 - 62][t2] = ((gamma[t2] * x_norm[t4 - 62][t2]) + beta[t2]);;
  }
}
}

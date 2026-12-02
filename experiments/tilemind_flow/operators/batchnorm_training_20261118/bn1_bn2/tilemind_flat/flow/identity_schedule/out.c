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
/* NCHW, batch32, FP32 accumulation; supplied two-pass variance algorithm.
 * EPSILON preserves the original unsuffixed 0.00001 constant. */
void kernel(const float input[restrict 1048576], float output[restrict 1048576],
            float x_norm[restrict 1048576], const float gamma[restrict 32],
            const float beta[restrict 32], float mean[restrict 32],
            float variance[restrict 32], float running_mean[restrict 32],
            float running_var[restrict 32], float sum[restrict 32],
            float sq[restrict 32], float inv[restrict 32])
{
  int s1, s2, s3, s4, s5, s6;
  register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  sq[t2] = 0.0f;;
  sum[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=1023;t6++) {
      sum[t2] = (sum[t2] + input[1024 * t2 + 32768 * t4 + t6]);;
    }
  }
  mean[t2] = (sum[t2] * (1.0f / (32 * 1024)));;
  running_mean[t2] = (((1.0f - 0.1f) * running_mean[t2]) + (0.1f * mean[t2]));;
  for (t4=31;t4<=62;t4++) {
    for (t6=0;t6<=1023;t6++) {
      sq[t2] = (sq[t2] + ((input[1024 * t2 + 32768 * t4 + t6 - 1015808] - mean[t2]) * (input[1024 * t2 + 32768 * t4 + t6 - 1015808] - mean[t2])));;
    }
  }
  variance[t2] = (sq[t2] * (1.0f / (32 * 1024)));;
  inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
  for (t4=0;t4<=1023;t4++) {
    x_norm[1024 * t2 + t4] = ((input[1024 * t2 + t4] - mean[t2]) * inv[t2]);;
    output[1024 * t2 + t4] = ((gamma[t2] * x_norm[1024 * t2 + t4]) + beta[t2]);;
  }
  running_var[t2] = (((1.0f - 0.1f) * running_var[t2]) + (0.1f * (variance[t2] * (((float) (32 * 1024)) / (((float) (32 * 1024)) - 1.0f)))));;
  for (t4=63;t4<=93;t4++) {
    inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
    for (t6=0;t6<=1023;t6++) {
      x_norm[1024 * t2 + 32768 * t4 + t6 - 2031616] = ((input[1024 * t2 + 32768 * t4 + t6 - 2031616] - mean[t2]) * inv[t2]);;
      output[1024 * t2 + 32768 * t4 + t6 - 2031616] = ((gamma[t2] * x_norm[1024 * t2 + 32768 * t4 + t6 - 2031616]) + beta[t2]);;
    }
  }
}
}

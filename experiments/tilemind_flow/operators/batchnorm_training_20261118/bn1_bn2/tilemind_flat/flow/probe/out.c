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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  sq[t5] = 0.0f;;
}
for (t5=0;t5<=31;t5++) {
  sum[t5] = 0.0f;;
}
for (t5=0;t5<=31;t5++) {
  for (t7=0;t7<=31;t7++) {
    for (t9=0;t9<=1023;t9++) {
      sum[t5] = (sum[t5] + input[1024 * t5 + 32768 * t7 + t9]);;
    }
  }
}
for (t5=0;t5<=31;t5++) {
  mean[t5] = (sum[t5] * (1.0f / (32 * 1024)));;
}
for (t5=0;t5<=31;t5++) {
  running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * mean[t5]));;
}
for (t5=0;t5<=31;t5++) {
  for (t7=31;t7<=62;t7++) {
    for (t9=0;t9<=1023;t9++) {
      sq[t5] = (sq[t5] + ((input[1024 * t5 + 32768 * t7 + t9 - 1015808] - mean[t5]) * (input[1024 * t5 + 32768 * t7 + t9 - 1015808] - mean[t5])));;
    }
  }
}
for (t5=0;t5<=31;t5++) {
  variance[t5] = (sq[t5] * (1.0f / (32 * 1024)));;
}
for (t5=0;t5<=31;t5++) {
  inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));;
}
for (t5=0;t5<=31;t5++) {
  for (t7=0;t7<=1023;t7++) {
    x_norm[1024 * t5 + t7] = ((input[1024 * t5 + t7] - mean[t5]) * inv[t5]);;
    output[1024 * t5 + t7] = ((gamma[t5] * x_norm[1024 * t5 + t7]) + beta[t5]);;
  }
}
for (t5=0;t5<=31;t5++) {
  running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) + (0.1f * (variance[t5] * (((float) (32 * 1024)) / (((float) (32 * 1024)) - 1.0f)))));;
}
for (t5=0;t5<=31;t5++) {
  for (t7=63;t7<=93;t7++) {
    inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));;
    for (t9=0;t9<=1023;t9++) {
      x_norm[1024 * t5 + 32768 * t7 + t9 - 2031616] = ((input[1024 * t5 + 32768 * t7 + t9 - 2031616] - mean[t5]) * inv[t5]);;
      output[1024 * t5 + 32768 * t7 + t9 - 2031616] = ((gamma[t5] * x_norm[1024 * t5 + 32768 * t7 + t9 - 2031616]) + beta[t5]);;
    }
  }
}
}

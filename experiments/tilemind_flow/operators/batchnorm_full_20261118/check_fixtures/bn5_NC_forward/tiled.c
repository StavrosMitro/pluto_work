#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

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
  int t1, t2, t3, t4, t5, t6, t7, t8;
  register int lbv, ubv;
  for (t5 = 0; t5 <= 511; t5++) {
    sq[t5] = 0.0f;
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    sum[t5] = 0.0f;
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    for (t7 = 0; t7 <= 31; t7++) {
      sum[t5] += input[t7][t5];
      ;
    }
  }
  for (t5 = 0; t5 <= 511; t5++) {
    mean[t5] = (sum[t5] * (1.0f / 32.0f));
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * mean[t5]));
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    for (t7 = 31; t7 <= 62; t7++) {
      sq[t5] +=
          ((input[t7 - 31][t5] - mean[t5]) * (input[t7 - 31][t5] - mean[t5]));
      ;
    }
  }
  for (t5 = 0; t5 <= 511; t5++) {
    variance[t5] = (sq[t5] * (1.0f / 32.0f));
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    x_norm[0][t5] = ((input[0][t5] - mean[t5]) * inv[t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    output[0][t5] = ((gamma[t5] * x_norm[0][t5]) + beta[t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) +
                       (0.1f * (variance[t5] * (32.0f / 31.0f))));
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    for (t7 = 63; t7 <= 93; t7++) {
      inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
      ;
      x_norm[t7 - 62][t5] = ((input[t7 - 62][t5] - mean[t5]) * inv[t5]);
      ;
      output[t7 - 62][t5] = ((gamma[t5] * x_norm[t7 - 62][t5]) + beta[t5]);
      ;
    }
  }
}

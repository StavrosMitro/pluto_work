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
#pragma scop



  for (s1 = 0; s1 <= 511; s1++) {
    sq[s1] = 0.0f;
    ;
    sum[s1] = 0.0f;
    ;
    for (s2 = 0; s2 <= 31; s2++) {
      sum[s1] += input[s2][s1];
      ;
    }
    mean[s1] = (sum[s1] * (1.0f / 32.0f));
    ;
    running_mean[s1] = (((1.0f - 0.1f) * running_mean[s1]) + (0.1f * mean[s1]));
    ;
    for (s2 = 31; s2 <= 62; s2++) {
      sq[s1] += ((input[(s2 - 31)][s1] - mean[s1]) *
                 (input[(s2 - 31)][s1] - mean[s1]));
      ;
    }
    variance[s1] = (sq[s1] * (1.0f / 32.0f));
    ;
    inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
    ;
    x_norm[0][s1] = ((input[0][s1] - mean[s1]) * inv[s1]);
    ;
    output[0][s1] = ((gamma[s1] * x_norm[0][s1]) + beta[s1]);
    ;
    running_var[s1] = (((1.0f - 0.1f) * running_var[s1]) +
                       (0.1f * (variance[s1] * (32.0f / 31.0f))));
    ;
    for (s2 = 63; s2 <= 93; s2++) {
      inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
      ;
      x_norm[(s2 - 62)][s1] = ((input[(s2 - 62)][s1] - mean[s1]) * inv[s1]);
      ;
      output[(s2 - 62)][s1] = ((gamma[s1] * x_norm[(s2 - 62)][s1]) + beta[s1]);
      ;
    }
  }

#pragma endscop
}

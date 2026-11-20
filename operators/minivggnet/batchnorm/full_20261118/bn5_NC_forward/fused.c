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
  int t1, t2, t3, t4, t5, t6;
  register int lbv, ubv;
  for (t1 = 0; t1 <= 511; t1++) {
    sq[t1] = 0.0f;
    ;
    sum[t1] = 0.0f;
    ;
    for (t2 = 0; t2 <= 31; t2++) {
      sum[t1] += input[t2][t1];
      ;
    }
    mean[t1] = (sum[t1] * (1.0f / 32.0f));
    ;
    running_mean[t1] = (((1.0f - 0.1f) * running_mean[t1]) + (0.1f * mean[t1]));
    ;
    for (t2 = 31; t2 <= 62; t2++) {
      sq[t1] += ((input[(t2 - 31)][t1] - mean[t1]) *
                 (input[(t2 - 31)][t1] - mean[t1]));
      ;
    }
    variance[t1] = (sq[t1] * (1.0f / 32.0f));
    ;
    inv[t1] = (1.0f / sqrtf(variance[t1] + 0.00001));
    ;
    x_norm[0][t1] = ((input[0][t1] - mean[t1]) * inv[t1]);
    ;
    output[0][t1] = ((gamma[t1] * x_norm[0][t1]) + beta[t1]);
    ;
    running_var[t1] = (((1.0f - 0.1f) * running_var[t1]) +
                       (0.1f * (variance[t1] * (32.0f / 31.0f))));
    ;
    for (t2 = 63; t2 <= 93; t2++) {
      inv[t1] = (1.0f / sqrtf(variance[t1] + 0.00001));
      ;
      x_norm[(t2 - 62)][t1] = ((input[(t2 - 62)][t1] - mean[t1]) * inv[t1]);
      ;
      output[(t2 - 62)][t1] = ((gamma[t1] * x_norm[(t2 - 62)][t1]) + beta[t1]);
      ;
    }
  }
}

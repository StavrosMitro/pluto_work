#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

#include <math.h>
#include <stddef.h>
void kernel(const float input[restrict 32][32][1024],
            float output[restrict 32][32][1024],
            float x_norm[restrict 32][32][1024], const float gamma[restrict 32],
            const float beta[restrict 32], float mean[restrict 32],
            float variance[restrict 32], float running_mean[restrict 32],
            float running_var[restrict 32], float sum[restrict 32],
            float sq[restrict 32], float inv[restrict 32]) {
  int s1;
  int s2;
  int s3;
  int s4;
  int s5;
  int s6;
  register int l0;
  register int u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
  register int lbv, ubv;
  for (t2 = 0; t2 <= 31; t2++) {
    sq[t2] = 0.0f;
    ;
    sum[t2] = 0.0f;
    ;
    for (t7 = 0; t7 <= 31; t7++) {
      for (t9 = 0; t9 <= 1023; t9++) {
        sum[t2] = (sum[t2] + input[t7][t2][t9]);
        ;
      }
    }
    mean[t2] = (sum[t2] * (1.0f / (32 * 1024)));
    ;
    running_mean[t2] = (((1.0f - 0.1f) * running_mean[t2]) + (0.1f * mean[t2]));
    ;
    for (t7 = 31; t7 <= 62; t7++) {
      for (t9 = 0; t9 <= 1023; t9++) {
        sq[t2] = (sq[t2] + ((input[t7 - 31][t2][t9] - mean[t2]) *
                            (input[t7 - 31][t2][t9] - mean[t2])));
        ;
      }
    }
    variance[t2] = (sq[t2] * (1.0f / (32 * 1024)));
    ;
    inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));
    ;
    for (t4 = 0; t4 <= 7; t4++) {
      for (t7 = 128 * t4; t7 <= 128 * t4 + 127; t7++) {
        x_norm[0][t2][t7] = ((input[0][t2][t7] - mean[t2]) * inv[t2]);
        ;
        output[0][t2][t7] = ((gamma[t2] * x_norm[0][t2][t7]) + beta[t2]);
        ;
      }
    }
    running_var[t2] =
        (((1.0f - 0.1f) * running_var[t2]) +
         (0.1f * (variance[t2] *
                  (((float)(32 * 1024)) / (((float)(32 * 1024)) - 1.0f)))));
    ;
    for (t7 = 63; t7 <= 93; t7++) {
      inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));
      ;
      for (t9 = 0; t9 <= 1023; t9++) {
        x_norm[t7 - 62][t2][t9] =
            ((input[t7 - 62][t2][t9] - mean[t2]) * inv[t2]);
        ;
        output[t7 - 62][t2][t9] =
            ((gamma[t2] * x_norm[t7 - 62][t2][t9]) + beta[t2]);
        ;
      }
    }
  }
}

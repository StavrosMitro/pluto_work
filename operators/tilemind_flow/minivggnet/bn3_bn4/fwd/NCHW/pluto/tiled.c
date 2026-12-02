#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

#include <math.h>
#include <stddef.h>
void kernel(const float input[restrict 32][64][256],
            float output[restrict 32][64][256],
            float x_norm[restrict 32][64][256], const float gamma[restrict 64],
            const float beta[restrict 64], float mean[restrict 64],
            float variance[restrict 64], float running_mean[restrict 64],
            float running_var[restrict 64], float sum[restrict 64],
            float sq[restrict 64], float inv[restrict 64]) {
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
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      sq[t5] = 0.0f;
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      sum[t5] = 0.0f;
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 31; t7++) {
        for (t9 = 0; t9 <= 255; t9++) {
          sum[t5] = (sum[t5] + input[t7][t5][t9]);
          ;
        }
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      mean[t5] = (sum[t5] * (1.0f / (32 * 256)));
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      running_mean[t5] =
          (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * mean[t5]));
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 31; t7 <= 62; t7++) {
        for (t9 = 0; t9 <= 255; t9++) {
          sq[t5] = (sq[t5] + ((input[t7 - 31][t5][t9] - mean[t5]) *
                              (input[t7 - 31][t5][t9] - mean[t5])));
          ;
        }
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      variance[t5] = (sq[t5] * (1.0f / (32 * 256)));
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 255; t7++) {
        x_norm[0][t5][t7] = ((input[0][t5][t7] - mean[t5]) * inv[t5]);
        ;
        output[0][t5][t7] = ((gamma[t5] * x_norm[0][t5][t7]) + beta[t5]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      running_var[t5] =
          (((1.0f - 0.1f) * running_var[t5]) +
           (0.1f * (variance[t5] *
                    (((float)(32 * 256)) / (((float)(32 * 256)) - 1.0f)))));
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 63; t7 <= 93; t7++) {
        inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
        ;
        for (t9 = 0; t9 <= 255; t9++) {
          x_norm[t7 - 62][t5][t9] =
              ((input[t7 - 62][t5][t9] - mean[t5]) * inv[t5]);
          ;
          output[t7 - 62][t5][t9] =
              ((gamma[t5] * x_norm[t7 - 62][t5][t9]) + beta[t5]);
          ;
        }
      }
    }
  }
}

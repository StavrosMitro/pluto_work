#include <math.h>
#include <stddef.h>
void kernel(const float input[restrict 32][32][1024],
            float output[restrict 32][32][1024],
            float x_norm[restrict 32][32][1024], const float gamma[restrict 32],
            const float beta[restrict 32], float mean[restrict 32],
            float variance[restrict 32], float running_mean[restrict 32],
            float running_var[restrict 32], float sum[restrict 32],
            float sq[restrict 32], float inv[restrict 32]) {
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  register int lbv;
  register int ubv;
  for (t1 = 0; t1 <= 31; t1++) {
    sq[t1] = 0.0f;
    sum[t1] = 0.0f;
    for (t2 = 0; t2 <= 31; t2++) {
      for (t4 = 0; t4 <= 1023; t4++) {
        sum[t1] = sum[t1] + input[t2][t1][t4];
      }
    }

    mean[t1] = sum[t1] * (1.0f / (32 * 1024));
    ;
    running_mean[t1] = ((1.0f - 0.1f) * running_mean[t1]) + (0.1f * mean[t1]);
    ;
    for (t2 = 31; t2 <= 62; t2++) {
      for (t4 = 0; t4 <= 1023; t4++) {
        sq[t1] = sq[t1] + ((input[t2 - 31][t1][t4] - mean[t1]) *
                           (input[t2 - 31][t1][t4] - mean[t1]));
      }
    }

    variance[t1] = sq[t1] * (1.0f / (32 * 1024));
    ;
    inv[t1] = 1.0f / sqrtf(variance[t1] + 0.00001);
    ;
    lbv = 0;
    ubv = 1023;
#pragma ivdep
#pragma vector always
    for (t4 = lbv; t4 <= ubv; t4++) {
      x_norm[0][t1][t4] = (input[0][t1][t4] - mean[t1]) * inv[t1];
      ;
      output[0][t1][t4] = (gamma[t1] * x_norm[0][t1][t4]) + beta[t1];
      ;
    }

    running_var[t1] = ((1.0f - 0.1f) * running_var[t1]) +
                      (0.1f * (variance[t1] * (((float)(32 * 1024)) /
                                               (((float)(32 * 1024)) - 1.0f))));
    ;
    for (t2 = 63; t2 <= 93; t2++) {
      inv[t1] = 1.0f / sqrtf(variance[t1] + 0.00001);
      ;
      lbv = 0;
      ubv = 1023;
#pragma ivdep
#pragma vector always
      for (t4 = lbv; t4 <= ubv; t4++) {
        x_norm[t2 - 62][t1][t4] = (input[t2 - 62][t1][t4] - mean[t1]) * inv[t1];
        ;
        output[t2 - 62][t1][t4] =
            (gamma[t1] * x_norm[t2 - 62][t1][t4]) + beta[t1];
        ;
      }
    }
  }
}

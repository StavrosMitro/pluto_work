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
#pragma scop



  for (s1 = 0; s1 <= 31; s1++)
  {
    sq[s1] = 0.0f;
    sum[s1] = 0.0f;
    for (s2 = 0; s2 <= 31; s2++)
    {
      for (s4 = 0; s4 <= 1023; s4++)
      {
        sum[s1] = (sum[s1] + input[1024 * s1 + 32768 * s2 + s4]);
      }
    }
    mean[s1] = (sum[s1] * (1.0f / (32 * 1024)));
    ;
    running_mean[s1] = (((1.0f - 0.1f) * running_mean[s1]) + (0.1f * mean[s1]));
    ;
    for (s2 = 31; s2 <= 62; s2++)
    {
      for (s4 = 0; s4 <= 1023; s4++)
      {
        sq[s1] =
            (sq[s1] + ((input[1024 * s1 + 32768 * (s2 - 31) + s4] - mean[s1]) *
                       (input[1024 * s1 + 32768 * (s2 - 31) + s4] - mean[s1])));
      }
    }
    variance[s1] = (sq[s1] * (1.0f / (32 * 1024)));
    ;
    inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
    ;
    l0 = 0;
    u0 = 1023;


    for (s4 = l0; s4 <= u0; s4++)
    {
      x_norm[32768 * 0 + 1024 * s1 + s4] =
          ((input[32768 * 0 + 1024 * s1 + s4] - mean[s1]) * inv[s1]);
      ;
      output[32768 * 0 + 1024 * s1 + s4] =
          ((gamma[s1] * x_norm[32768 * 0 + 1024 * s1 + s4]) + beta[s1]);
      ;
    }
    running_var[s1] =
        (((1.0f - 0.1f) * running_var[s1]) +
         (0.1f * (variance[s1] *
                  (((float)(32 * 1024)) / (((float)(32 * 1024)) - 1.0f)))));
    ;
    for (s2 = 63; s2 <= 93; s2++)
    {
      inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
      ;
      l0 = 0;
      u0 = 1023;


      for (s4 = l0; s4 <= u0; s4++)
      {
        x_norm[32768 * (s2 - 62) + 1024 * s1 + s4] =
            ((input[32768 * (s2 - 62) + 1024 * s1 + s4] - mean[s1]) * inv[s1]);
        ;
        output[32768 * (s2 - 62) + 1024 * s1 + s4] =
            ((gamma[s1] * x_norm[32768 * (s2 - 62) + 1024 * s1 + s4]) +
             beta[s1]);
        ;
      }
    }
  }

#pragma endscop
}

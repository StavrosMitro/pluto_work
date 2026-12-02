#include <math.h>
#include <stddef.h>
void kernel(const float input[restrict 32][32][1024], float output[restrict 32][32][1024], float x_norm[restrict 32][32][1024], const float gamma[restrict 32], const float beta[restrict 32], float mean[restrict 32], float variance[restrict 32], float running_mean[restrict 32], float running_var[restrict 32], float sum[restrict 32], float sq[restrict 32], float inv[restrict 32])
{
  int s1;
  int s2;
  int s3;
  int s4;
  int s5;
  int s6;
  register int l0;
  register int u0;
#pragma scop









  for (s1 = 0; s1 <= 31; s1++)
  {
    sq[s1] = 0.0f;
    sum[s1] = 0.0f;
    for (s2 = 0; s2 <= 31; s2++)
    {
      for (s4 = 0; s4 <= 1023; s4++)
      {
        sum[s1] = sum[s1] + input[s2][s1][s4];
      }

    }

    mean[s1] = sum[s1] * (1.0f / (32 * 1024));
    ;
    running_mean[s1] = ((1.0f - 0.1f) * running_mean[s1]) + (0.1f * mean[s1]);
    ;
    for (s2 = 31; s2 <= 62; s2++)
    {
      for (s4 = 0; s4 <= 1023; s4++)
      {
        sq[s1] = sq[s1] + ((input[s2 - 31][s1][s4] - mean[s1]) * (input[s2 - 31][s1][s4] - mean[s1]));
      }

    }

    variance[s1] = sq[s1] * (1.0f / (32 * 1024));
    ;
    inv[s1] = 1.0f / sqrtf(variance[s1] + 0.00001);
    ;
    l0 = 0;
    u0 = 1023;


    for (s4 = l0; s4 <= u0; s4++)
    {
      x_norm[0][s1][s4] = (input[0][s1][s4] - mean[s1]) * inv[s1];
      ;
      output[0][s1][s4] = (gamma[s1] * x_norm[0][s1][s4]) + beta[s1];
      ;
    }

    running_var[s1] = ((1.0f - 0.1f) * running_var[s1]) + (0.1f * (variance[s1] * (((float) (32 * 1024)) / (((float) (32 * 1024)) - 1.0f))));
    ;
    for (s2 = 63; s2 <= 93; s2++)
    {
      inv[s1] = 1.0f / sqrtf(variance[s1] + 0.00001);
      ;
      l0 = 0;
      u0 = 1023;


      for (s4 = l0; s4 <= u0; s4++)
      {
        x_norm[s2 - 62][s1][s4] = (input[s2 - 62][s1][s4] - mean[s1]) * inv[s1];
        ;
        output[s2 - 62][s1][s4] = (gamma[s1] * x_norm[s2 - 62][s1][s4]) + beta[s1];
        ;
      }

    }

  }


#pragma endscop
}

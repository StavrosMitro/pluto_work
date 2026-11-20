#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
#pragma ivdep
#pragma vector always
#pragma ivdep
#pragma vector always
#pragma ivdep
#pragma vector always
#pragma ivdep
#pragma vector always
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][64][288];
float R[32][64][288];
float bn_mean[64];
float bn_var[64];
float bn_gamma[64];
float bn_beta[64];
float bn_running_mean[64];
float bn_running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float bn_invstd[32][64];
float Xnorm[32][64][16][16];
float Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void)
{
  int s1;
  int s2;
  int s3;
  int s4;
  int s5;
  int s6;
  int s7;
  int s8;
  int s9;
  register int l0;
  register int u0;
#pragma scop












  for (s1 = 0; s1 <= 63; s1++)
  {
    bn_sqsum[s1] = 0.0f;
    ;
    bn_sum[s1] = 0.0f;
    ;
    for (s2 = 0; s2 <= 31; s2++)
    {
      l0 = 0;
      u0 = 287;
      for (s4 = l0; s4 <= u0; s4++)
      {
        O[s2][s1][s4] = bias[s1];
        ;
      }

      for (s5 = 0; s5 <= 63; s5++)
      {
        for (s6 = 2 * s5; s6 <= ((2 * s5) + 2); s6++)
        {
          for (s7 = (2 * s5) + (2 * s6); s7 <= (((2 * s5) + (2 * s6)) + 2); s7++)
          {
            for (s4 = 0; s4 <= 287; s4++)
            {
              O[s2][s1][s4] += I[s2][s5][(s4 + (18 * (((-2) * s5) + s6))) + ((((-2) * s5) - (2 * s6)) + s7)] * W[s1][s5][((-2) * s5) + s6][(((-2) * s5) - (2 * s6)) + s7];
              ;
            }

          }

        }

      }

      l0 = 0;
      u0 = 287;
      for (s4 = l0; s4 <= u0; s4++)
      {
        R[s2][s1][s4] = (O[s2][s1][s4] > 0.0f) ? (O[s2][s1][s4]) : (0.0f);
        ;
      }

      for (s4 = 0; s4 <= 15; s4++)
      {
        for (s5 = 15 * s4; s5 <= ((15 * s4) + 15); s5++)
        {
          bn_sum[s1] += R[s2][s1][(18 * s4) + (((-15) * s4) + s5)];
          ;
        }

      }

    }

    bn_mean[s1] = bn_sum[s1] * (1.0f / 8192);
    ;
    bn_running_mean[s1] = ((1.0f - 0.1f) * bn_running_mean[s1]) + (0.1f * bn_mean[s1]);
    ;
    for (s2 = 31; s2 <= 62; s2++)
    {
      for (s4 = 0; s4 <= 15; s4++)
      {
        for (s5 = 15 * s4; s5 <= ((15 * s4) + 15); s5++)
        {
          bn_sqsum[s1] += (R[s2 - 31][s1][(18 * s4) + (((-15) * s4) + s5)] - bn_mean[s1]) * (R[s2 - 31][s1][(18 * s4) + (((-15) * s4) + s5)] - bn_mean[s1]);
          ;
        }

      }

    }

    bn_var[s1] = bn_sqsum[s1] * (1.0f / 8192);
    ;
    bn_invstd[0][s1] = 1.0f / sqrtf(bn_var[s1] + 0.00001);
    ;
    for (s4 = 0; s4 <= 15; s4++)
    {
      l0 = 0;
      u0 = 15;
      for (s5 = l0; s5 <= u0; s5++)
      {
        Xnorm[0][s1][s4][s5] = (R[0][s1][(18 * s4) + s5] - bn_mean[s1]) * bn_invstd[0][s1];
        ;
        Y[0][s1][s4][s5] = (bn_gamma[s1] * Xnorm[0][s1][s4][s5]) + bn_beta[s1];
        ;
      }

    }

    bn_running_var[s1] = ((1.0f - 0.1f) * bn_running_var[s1]) + (0.1f * (bn_var[s1] * (((float) 8192) / (((float) 8192) - 1.0f))));
    ;
    for (s2 = 63; s2 <= 93; s2++)
    {
      bn_invstd[s2 - 62][s1] = 1.0f / sqrtf(bn_var[s1] + 0.00001);
      ;
      for (s4 = 0; s4 <= 15; s4++)
      {
        l0 = 0;
        u0 = 15;
        for (s5 = l0; s5 <= u0; s5++)
        {
          Xnorm[s2 - 62][s1][s4][s5] = (R[s2 - 62][s1][(18 * s4) + s5] - bn_mean[s1]) * bn_invstd[s2 - 62][s1];
          ;
          Y[s2 - 62][s1][s4][s5] = (bn_gamma[s1] * Xnorm[s2 - 62][s1][s4][s5]) + bn_beta[s1];
          ;
        }

      }

    }

  }


#pragma endscop
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];
float R[32][64][16][16];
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
  int s10;
  int s11;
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
      for (s3 = 0; s3 <= 15; s3++)
      {
        for (s4 = 0; s4 <= 15; s4++)
        {
          O[s2][s1][s3][s4] = bias[s1];
        }

        for (s6 = 0; s6 <= 63; s6++)
        {
          for (s7 = 2 * s6; s7 <= ((2 * s6) + 2); s7++)
          {
            for (s8 = (2 * s6) + (2 * s7); s8 <= (((2 * s6) + (2 * s7)) + 2); s8++)
            {
              for (s4 = 0; s4 <= 15; s4++)
              {
                O[s2][s1][s3][s4] += I[s2][s6][s3 + (((-2) * s6) + s7)][s4 + ((((-2) * s6) - (2 * s7)) + s8)] * W[s1][s6][((-2) * s6) + s7][(((-2) * s6) - (2 * s7)) + s8];
                ;
              }

            }

          }

        }

        for (s4 = 0; s4 <= 15; s4++)
        {
          R[s2][s1][s3][s4] = (O[s2][s1][s3][s4] > 0.0f) ? (O[s2][s1][s3][s4]) : (0.0f);
          bn_sum[s1] += R[s2][s1][s3][s4];
        }

      }

    }

    bn_mean[s1] = bn_sum[s1] * (1.0f / 8192);
    ;
    bn_running_mean[s1] = ((1.0f - 0.1f) * bn_running_mean[s1]) + (0.1f * bn_mean[s1]);
    ;
    for (s2 = 31; s2 <= 62; s2++)
    {
      for (s3 = 15; s3 <= 30; s3++)
      {
        for (s4 = 15; s4 <= 30; s4++)
        {
          bn_sqsum[s1] += (R[s2 - 31][s1][s3 - 15][s4 - 15] - bn_mean[s1]) * (R[s2 - 31][s1][s3 - 15][s4 - 15] - bn_mean[s1]);
          ;
        }

      }

    }

    bn_var[s1] = bn_sqsum[s1] * (1.0f / 8192);
    ;
    bn_invstd[0][s1] = 1.0f / sqrtf(bn_var[s1] + 0.00001);
    ;
    Xnorm[0][s1][0][0] = (R[0][s1][0][0] - bn_mean[s1]) * bn_invstd[0][s1];
    ;
    Y[0][s1][0][0] = (bn_gamma[s1] * Xnorm[0][s1][0][0]) + bn_beta[s1];
    ;
    bn_running_var[s1] = ((1.0f - 0.1f) * bn_running_var[s1]) + (0.1f * (bn_var[s1] * (((float) 8192) / (((float) 8192) - 1.0f))));
    ;
    for (s4 = 31; s4 <= 45; s4++)
    {
      Xnorm[0][s1][0][s4 - 30] = (R[0][s1][0][s4 - 30] - bn_mean[s1]) * bn_invstd[0][s1];
      ;
      Y[0][s1][0][s4 - 30] = (bn_gamma[s1] * Xnorm[0][s1][0][s4 - 30]) + bn_beta[s1];
      ;
    }

    for (s3 = 31; s3 <= 45; s3++)
    {
      for (s4 = 30; s4 <= 45; s4++)
      {
        Xnorm[0][s1][s3 - 30][s4 - 30] = (R[0][s1][s3 - 30][s4 - 30] - bn_mean[s1]) * bn_invstd[0][s1];
        ;
        Y[0][s1][s3 - 30][s4 - 30] = (bn_gamma[s1] * Xnorm[0][s1][s3 - 30][s4 - 30]) + bn_beta[s1];
        ;
      }

    }

    for (s2 = 63; s2 <= 93; s2++)
    {
      bn_invstd[s2 - 62][s1] = 1.0f / sqrtf(bn_var[s1] + 0.00001);
      ;
      for (s3 = 30; s3 <= 45; s3++)
      {
        for (s4 = 30; s4 <= 45; s4++)
        {
          Xnorm[s2 - 62][s1][s3 - 30][s4 - 30] = (R[s2 - 62][s1][s3 - 30][s4 - 30] - bn_mean[s1]) * bn_invstd[s2 - 62][s1];
          ;
          Y[s2 - 62][s1][s3 - 30][s4 - 30] = (bn_gamma[s1] * Xnorm[s2 - 62][s1][s3 - 30][s4 - 30]) + bn_beta[s1];
          ;
        }

      }

    }

  }


#pragma endscop
}

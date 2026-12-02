#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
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
  register int l0;
  register int u0;
#pragma scop










  for (s1 = 0; s1 <= 31; s1++)
  {
    for (s2 = 0; s2 <= 63; s2++)
    {
      for (s3 = 0; s3 <= 287; s3++)
      {
        O[s1][s2][s3] = bias[s2];
      }

      for (s4 = 0; s4 <= 63; s4++)
      {
        for (s5 = 2 * s4; s5 <= ((2 * s4) + 2); s5++)
        {
          for (s6 = 0; s6 <= 2; s6++)
          {
            for (s3 = 0; s3 <= 287; s3++)
            {
              O[s1][s2][s3] += I[s1][s4][(s3 + (18 * (((-2) * s4) + s5))) + s6] * W[s2][s4][((-2) * s4) + s5][s6];
              ;
            }

          }

        }

      }

      for (s3 = 0; s3 <= 287; s3++)
      {
        R[s1][s2][s3] = (O[s1][s2][s3] > 0.0f) ? (O[s1][s2][s3]) : (0.0f);
      }

    }

  }


#pragma endscop
}

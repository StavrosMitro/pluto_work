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
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  register int lbv;
  register int ubv;
#pragma scop










  for (t1 = 0; t1 <= 31; t1++)
  {
    for (t2 = 0; t2 <= 63; t2++)
    {
      for (t3 = 0; t3 <= 287; t3++)
      {
        O[t1][t2][t3] = bias[t2];
      }

      for (t4 = 0; t4 <= 63; t4++)
      {
        for (t5 = 2 * t4; t5 <= ((2 * t4) + 2); t5++)
        {
          for (t6 = 0; t6 <= 2; t6++)
          {
            for (t3 = 0; t3 <= 287; t3++)
            {
              O[t1][t2][t3] += I[t1][t4][(t3 + (18 * (((-2) * t4) + t5))) + t6] * W[t2][t4][((-2) * t4) + t5][t6];
              ;
            }

          }

        }

      }

      for (t3 = 0; t3 <= 287; t3++)
      {
        R[t1][t2][t3] = (O[t1][t2][t3] > 0.0f) ? (O[t1][t2][t3]) : (0.0f);
      }

    }

  }


#pragma endscop
}

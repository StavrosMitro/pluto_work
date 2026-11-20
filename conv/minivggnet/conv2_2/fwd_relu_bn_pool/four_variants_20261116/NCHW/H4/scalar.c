
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))


float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void) {
/* CRB */
{

  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  register int lbv;
  register int ubv;
  for (t1 = 0; t1 <= 63; t1++)
  {
    bn_sqsum[t1] = 0.0f;
    ;
    bn_sum[t1] = 0.0f;
    ;
    for (t2 = 0; t2 <= 31; t2++)
    {
      for (t3 = 0; t3 <= 15; t3++)
      {
        for (t4 = 0; t4 <= 15; t4++)
        {
          O[t2][t1][t3][t4] = bias[t1];
        }

        for (t6 = 0; t6 <= 63; t6++)
        {
          for (t7 = 2 * t6; t7 <= ((2 * t6) + 2); t7++)
          {
            for (t8 = (2 * t6) + (2 * t7); t8 <= (((2 * t6) + (2 * t7)) + 2); t8++)
            {
              for (t4 = 0; t4 <= 15; t4++)
              {
                O[t2][t1][t3][t4] += I[t2][t6][t3 + (((-2) * t6) + t7)][t4 + ((((-2) * t6) - (2 * t7)) + t8)] * W[t1][t6][((-2) * t6) + t7][(((-2) * t6) - (2 * t7)) + t8];
                ;
              }

            }

          }

        }

        for (t4 = 0; t4 <= 15; t4++)
        {
          R[t2][t1][t3][t4] = (O[t2][t1][t3][t4] > 0.0f) ? (O[t2][t1][t3][t4]) : (0.0f);
          bn_sum[t1] += R[t2][t1][t3][t4];
        }

      }

    }

    bn_mean[t1] = bn_sum[t1] * (1.0f / 8192);
    ;
    bn_running_mean[t1] = ((1.0f - 0.1f) * bn_running_mean[t1]) + (0.1f * bn_mean[t1]);
    ;
    for (t2 = 31; t2 <= 62; t2++)
    {
      for (t3 = 15; t3 <= 30; t3++)
      {
        for (t4 = 15; t4 <= 30; t4++)
        {
          bn_sqsum[t1] += (R[t2 - 31][t1][t3 - 15][t4 - 15] - bn_mean[t1]) * (R[t2 - 31][t1][t3 - 15][t4 - 15] - bn_mean[t1]);
          ;
        }

      }

    }

    bn_var[t1] = bn_sqsum[t1] * (1.0f / 8192);
    ;
    bn_invstd[0][t1] = 1.0f / sqrtf(bn_var[t1] + 0.00001);
    ;
    Xnorm[0][t1][0][0] = (R[0][t1][0][0] - bn_mean[t1]) * bn_invstd[0][t1];
    ;
    Y[0][t1][0][0] = (bn_gamma[t1] * Xnorm[0][t1][0][0]) + bn_beta[t1];
    ;
    bn_running_var[t1] = ((1.0f - 0.1f) * bn_running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 8192) / (((float) 8192) - 1.0f))));
    ;
    for (t4 = 31; t4 <= 45; t4++)
    {
      Xnorm[0][t1][0][t4 - 30] = (R[0][t1][0][t4 - 30] - bn_mean[t1]) * bn_invstd[0][t1];
      ;
      Y[0][t1][0][t4 - 30] = (bn_gamma[t1] * Xnorm[0][t1][0][t4 - 30]) + bn_beta[t1];
      ;
    }

    for (t3 = 31; t3 <= 45; t3++)
    {
      for (t4 = 30; t4 <= 45; t4++)
      {
        Xnorm[0][t1][t3 - 30][t4 - 30] = (R[0][t1][t3 - 30][t4 - 30] - bn_mean[t1]) * bn_invstd[0][t1];
        ;
        Y[0][t1][t3 - 30][t4 - 30] = (bn_gamma[t1] * Xnorm[0][t1][t3 - 30][t4 - 30]) + bn_beta[t1];
        ;
      }

    }

    for (t2 = 63; t2 <= 93; t2++)
    {
      bn_invstd[t2 - 62][t1] = 1.0f / sqrtf(bn_var[t1] + 0.00001);
      ;
      for (t3 = 30; t3 <= 45; t3++)
      {
        for (t4 = 30; t4 <= 45; t4++)
        {
          Xnorm[t2 - 62][t1][t3 - 30][t4 - 30] = (R[t2 - 62][t1][t3 - 30][t4 - 30] - bn_mean[t1]) * bn_invstd[t2 - 62][t1];
          ;
          Y[t2 - 62][t1][t3 - 30][t4 - 30] = (bn_gamma[t1] * Xnorm[t2 - 62][t1][t3 - 30][t4 - 30]) + bn_beta[t1];
          ;
        }

      }

    }

  }


}
/* P */
{

  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=63;t2++) {
    for (t3=0;t3<=7;t3++) {
      lbv=0;
      ubv=7;
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        P[t1][t2][t3][t4] = ((((Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4]) ? Y[t1][t2][2 * t3][2 * t4] : Y[t1][t2][2 * t3 + 1][2 * t4]) >= ((Y[t1][t2][2 * t3][2 * t4 + 1] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1]) ? Y[t1][t2][2 * t3][2 * t4 + 1] : Y[t1][t2][2 * t3 + 1][2 * t4 + 1])) ? ((Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4]) ? Y[t1][t2][2 * t3][2 * t4] : Y[t1][t2][2 * t3 + 1][2 * t4]) : ((Y[t1][t2][2 * t3][2 * t4 + 1] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1]) ? Y[t1][t2][2 * t3][2 * t4 + 1] : Y[t1][t2][2 * t3 + 1][2 * t4 + 1]));;
        PoolIdx[t1][t2][t3][t4] = ((((Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4]) && (Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3][2 * t4 + 1])) && (Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1])) ? 0 : (((Y[t1][t2][2 * t3 + 1][2 * t4] >= Y[t1][t2][2 * t3][2 * t4 + 1]) && (Y[t1][t2][2 * t3 + 1][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1])) ? 2 : ((Y[t1][t2][2 * t3][2 * t4 + 1] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1]) ? 1 : 3)));;
      }
    }
  }
}

}
}

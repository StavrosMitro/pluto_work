#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

float I[32][18][18][64], W[3][3][64][64], bias[64];
float bn_gamma[64], bn_beta[64];
float O[512][16][64], R[512][16][64], Y[8192][64], XN[8192][64];
float mean[64], variance[64], running_mean[64], running_var[64];
float sum[64], sq[64], inv[64];

void forward_block(void)
{
    {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t4=0;t4<=15;t4++) {
    for (t6=1;t6<=64;t6++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        O[t7][t4][(t6-1)] = bias[(t6-1)];;
        O[t7][t4][0] += (I[t7 / 16][(t7 % 16) + (t6-1) / 192][t4 + (t6-1) / 64 - 3 * ((t6-1) / 192)][(t6-1) % 64] * W[(t6-1) / 192][(t6-1) / 64 - 3 * ((t6-1) / 192)][(t6-1) % 64][0]);;
      }
    }
    for (t6=65;t6<=574;t6++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        O[t7][t4][0] += (I[t7 / 16][(t7 % 16) + (t6-1) / 192][t4 + (t6-1) / 64 - 3 * ((t6-1) / 192)][(t6-1) % 64] * W[(t6-1) / 192][(t6-1) / 64 - 3 * ((t6-1) / 192)][(t6-1) % 64][0]);;
      }
    }
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t7=lbv;t7<=ubv;t7++) {
      O[t7][t4][0] += (I[t7 / 16][(t7 % 16) + 574 / 192][t4 + 574 / 64 - 3 * (574 / 192)][574 % 64] * W[574 / 192][574 / 64 - 3 * (574 / 192)][574 % 64][0]);;
      O[t7][t4][0] = last;;
    }
    for (t5=1;t5<=63;t5++) {
      for (t6=t5+1;t6<=t5+574;t6++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          O[t7][t4][t5] += (I[t7 / 16][(t7 % 16) + (-t5+t6-1) / 192][t4 + (-t5+t6-1) / 64 - 3 * ((-t5+t6-1) / 192)][(-t5+t6-1) % 64] * W[(-t5+t6-1) / 192][(-t5+t6-1) / 64 - 3 * ((-t5+t6-1) / 192)][(-t5+t6-1) % 64][t5]);;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        O[t7][t4][t5] += (I[t7 / 16][(t7 % 16) + 574 / 192][t4 + 574 / 64 - 3 * (574 / 192)][574 % 64] * W[574 / 192][574 / 64 - 3 * (574 / 192)][574 % 64][t5]);;
        O[t7][t4][t5] = last;;
      }
    }
  }
  for (t4=0;t4<=15;t4++) {
    for (t6=0;t6<=63;t6++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        R[t7][t4][t6] = activated;;
      }
    }
  }
}
for (t3=0;t3<=1;t3++) {
  for (t4=0;t4<=63;t4++) {
    for (t5=504*t3;t5<=min(511,504*t3+503);t5++) {
      for (t6=0;t6<=15;t6++) {
        sum[t4] = (((t5 + t6 >= 1 ? 0 : 1) ? 0.0f : sum[t4]) + activated);;
      }
    }
  }
}
    }
    for (int k = 0; k < 64; ++k)
        mean[k] = sum[k] * (1.0f / 8192);

    {
#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int p = 0; p < 512; ++p)
            for (int w = 0; w < 16; ++w) {
            if (p == 0 && w == 0)
                sq[k] = 0.0f;
            sq[k] += (R[p][w][k] - mean[k]) * (R[p][w][k] - mean[k]);
            if (p == 511 && w == 15) {
                variance[k] = sq[k] * (1.0f / 8192);
                running_mean[k] = (1.0f - 0.1f) * running_mean[k] + 0.1f * mean[k];
                running_var[k] = (1.0f - 0.1f) * running_var[k] +
                                 0.1f * (variance[k] * ((float)8192 / (8192 - 1)));
                inv[k] = 1.0f / sqrtf(variance[k] + 1.0e-5f);
            }
        }

#pragma endscop
    }
    {
#pragma scop
    for (int p = 0; p < 512; ++p)
            for (int w = 0; w < 16; ++w)
        for (int k = 0; k < 64; ++k) {
            XN[16*p + w][k] = (R[p][w][k] - mean[k]) * inv[k];
            Y[16*p + w][k] = bn_gamma[k] * XN[16*p + w][k] + bn_beta[k];
        }
#pragma endscop
    }
}

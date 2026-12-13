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

float P[256][8][64];
int PI[256][8][64];

void forward_block(void)
{
    {
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=31;t2++) {
    for (t4=16*t2;t4<=16*t2+15;t4++) {
      for (t5=1;t5<=16;t5++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          O[t4][(t5-1)][t7] = bias[t7];;
          O[t4][(t5-1)][t7] += (I[t4 / 16][(t4 % 16) + 0 / 192][(t5-1) + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t7]);;
        }
        for (t6=1;t6<=574;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            O[t4][(t5-1)][t7] += (I[t4 / 16][(t4 % 16) + t6 / 192][(t5-1) + t6 / 64 - 3 * (t6 / 192)][t6 % 64] * W[t6 / 192][t6 / 64 - 3 * (t6 / 192)][t6 % 64][t7]);;
          }
        }
      }
    }
    for (t4=16*t2;t4<=16*t2+15;t4++) {
      for (t6=0;t6<=15;t6++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          sum[t7] = (((t4 + t6 >= 1 ? 0 : 1) ? 0.0f : sum[t7]) + (R[t4][t6][t7] = (((O[t4][t6][t7] += (I[t4 / 16][(t4 % 16) + 2][t6 + 2][63] * W[2][2][63][t7])) > 0.0f) ? O[t4][t6][t7] : 0.0f)));;
        }
      }
    }
  }
}
    }
    {
  int t1, t2;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t2=lbv;t2<=ubv;t2++) {
    mean[t2] = (sum[t2] * (1.0f / 8192));;
  }
}
    }
    {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=15;t2++) {
    if (t2 == 0) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        sq[t5] = 0.0f;;
        sq[t5] += ((R[0][0][t5] - mean[t5]) * (R[0][0][t5] - mean[t5]));;
      }
      for (t4=1;t4<=15;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((R[0][t4][t5] - mean[t5]) * (R[0][t4][t5] - mean[t5]));;
        }
      }
    }
    for (t3=max(1,32*t2);t3<=min(510,32*t2+31);t3++) {
      for (t4=0;t4<=15;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((R[t3][t4][t5] - mean[t5]) * (R[t3][t4][t5] - mean[t5]));;
        }
      }
    }
    if (t2 == 15) {
      for (t4=0;t4<=14;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((R[511][t4][t5] - mean[t5]) * (R[511][t4][t5] - mean[t5]));;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * mean[t5]));;
        sq[t5] += ((R[511][15][t5] - mean[t5]) * (R[511][15][t5] - mean[t5]));;
        variance[t5] = (sq[t5] * (1.0f / 8192));;
        inv[t5] = (1.0f / sqrtf(variance[t5] + 1.0e-5f));;
        running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) + (0.1f * (variance[t5] * (((float) 8192) / (8192 - 1)))));;
      }
    }
  }
}
    }
    {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=7;t1++) {
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    for (t5=0;t5<=7;t5++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        XN[32 * t4 + 2 * t5 + 17][t6] = ((R[2 * t4 + 1][2 * t5 + 1][t6] - mean[t6]) * inv[t6]);;
        XN[32 * t4 + 2 * t5 + 16][t6] = ((R[2 * t4 + 1][2 * t5][t6] - mean[t6]) * inv[t6]);;
        Y[32 * t4 + 2 * t5 + 17][t6] = ((bn_gamma[t6] * XN[32 * t4 + 2 * t5 + 17][t6]) + bn_beta[t6]);;
        XN[32 * t4 + 2 * t5 + 1][t6] = ((R[2 * t4][2 * t5 + 1][t6] - mean[t6]) * inv[t6]);;
        Y[32 * t4 + 2 * t5 + 16][t6] = ((bn_gamma[t6] * XN[32 * t4 + 2 * t5 + 16][t6]) + bn_beta[t6]);;
        XN[32 * t4 + 2 * t5][t6] = ((R[2 * t4][2 * t5][t6] - mean[t6]) * inv[t6]);;
        Y[32 * t4 + 2 * t5 + 1][t6] = ((bn_gamma[t6] * XN[32 * t4 + 2 * t5 + 1][t6]) + bn_beta[t6]);;
        Y[32 * t4 + 2 * t5][t6] = ((bn_gamma[t6] * XN[32 * t4 + 2 * t5][t6]) + bn_beta[t6]);;
        PI[t4][t5][t6] = ((Y[32 * t4 + 2 * t5 + 17][t6] > ((Y[32 * t4 + 2 * t5 + 16][t6] > ((Y[32 * t4 + 2 * t5 + 1][t6] > Y[32 * t4 + 2 * t5][t6]) ? Y[32 * t4 + 2 * t5 + 1][t6] : Y[32 * t4 + 2 * t5][t6])) ? Y[32 * t4 + 2 * t5 + 16][t6] : ((Y[32 * t4 + 2 * t5 + 1][t6] > Y[32 * t4 + 2 * t5][t6]) ? Y[32 * t4 + 2 * t5 + 1][t6] : Y[32 * t4 + 2 * t5][t6]))) ? 3 : ((Y[32 * t4 + 2 * t5 + 16][t6] > ((Y[32 * t4 + 2 * t5 + 1][t6] > Y[32 * t4 + 2 * t5][t6]) ? Y[32 * t4 + 2 * t5 + 1][t6] : Y[32 * t4 + 2 * t5][t6])) ? 2 : ((Y[32 * t4 + 2 * t5 + 1][t6] > Y[32 * t4 + 2 * t5][t6]) ? 1 : 0)));;
        P[t4][t5][t6] = ((Y[32 * t4 + 2 * t5 + 17][t6] > ((Y[32 * t4 + 2 * t5 + 16][t6] > ((Y[32 * t4 + 2 * t5 + 1][t6] > Y[32 * t4 + 2 * t5][t6]) ? Y[32 * t4 + 2 * t5 + 1][t6] : Y[32 * t4 + 2 * t5][t6])) ? Y[32 * t4 + 2 * t5 + 16][t6] : ((Y[32 * t4 + 2 * t5 + 1][t6] > Y[32 * t4 + 2 * t5][t6]) ? Y[32 * t4 + 2 * t5 + 1][t6] : Y[32 * t4 + 2 * t5][t6]))) ? Y[32 * t4 + 2 * t5 + 17][t6] : ((Y[32 * t4 + 2 * t5 + 16][t6] > ((Y[32 * t4 + 2 * t5 + 1][t6] > Y[32 * t4 + 2 * t5][t6]) ? Y[32 * t4 + 2 * t5 + 1][t6] : Y[32 * t4 + 2 * t5][t6])) ? Y[32 * t4 + 2 * t5 + 16][t6] : ((Y[32 * t4 + 2 * t5 + 1][t6] > Y[32 * t4 + 2 * t5][t6]) ? Y[32 * t4 + 2 * t5 + 1][t6] : Y[32 * t4 + 2 * t5][t6])));;
      }
    }
  }
}
    }
}

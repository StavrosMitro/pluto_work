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
for (t1=0;t1<=1;t1++) {
  for (t3=0;t3<=21;t3++) {
    for (t4=545;t4<=559;t4++) {
      for (t5=24*t3;t5<=min(511,24*t3+23);t5++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          O[t5][(t4-545)][t7] = bias[t7];;
          O[t5][(t4-545)][t7] += (I[t5 / 16][(t5 % 16) + 0 / 192][(t4-545) + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t7]);;
        }
        for (t6=1;t6<=575;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            O[t5][(t4-545)][t7] += (I[t5 / 16][(t5 % 16) + t6 / 192][(t4-545) + t6 / 64 - 3 * (t6 / 192)][t6 % 64] * W[t6 / 192][t6 / 64 - 3 * (t6 / 192)][t6 % 64][t7]);;
          }
        }
      }
    }
    for (t5=24*t3;t5<=min(511,24*t3+23);t5++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        O[t5][15][t7] = bias[t7];;
        O[t5][15][t7] += (I[t5 / 16][(t5 % 16) + 0 / 192][15 + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t7]);;
      }
      for (t6=1;t6<=574;t6++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          O[t5][15][t7] += (I[t5 / 16][(t5 % 16) + t6 / 192][15 + t6 / 64 - 3 * (t6 / 192)][t6 % 64] * W[t6 / 192][t6 / 64 - 3 * (t6 / 192)][t6 % 64][t7]);;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        R[t5][0][t7] = ((O[t5][0][t7] > 0.0f) ? O[t5][0][t7] : 0.0f);;
        O[t5][15][t7] += (I[t5 / 16][(t5 % 16) + 575 / 192][15 + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t7]);;
      }
    }
    for (t4=561;t4<=574;t4++) {
      for (t5=24*t3;t5<=min(511,24*t3+23);t5++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          R[t5][(t4-560)][t7] = ((O[t5][(t4-560)][t7] > 0.0f) ? O[t5][(t4-560)][t7] : 0.0f);;
        }
      }
    }
    for (t5=24*t3;t5<=min(511,24*t3+23);t5++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        R[t5][15][t7] = ((O[t5][15][t7] > 0.0f) ? O[t5][15][t7] : 0.0f);;
        sum[t7] += R[t5][0][t7];;
      }
      for (t6=576;t6<=590;t6++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          sum[t7] += R[t5][(t6-575)][t7];;
        }
      }
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t7=lbv;t7<=ubv;t7++) {
    sum[t7] = 0.0f;;
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t7=lbv;t7<=ubv;t7++) {
    mean[t7] = (sum[t7] * (1.0f / 8192));;
  }
}
    }
    {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=15;t2++) {
    if (t2 == 15) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        running_mean[t4] = (((1.0f - 0.1f) * running_mean[t4]) + (0.1f * mean[t4]));;
      }
    }
    for (t3=ceild(15*t2-15,16);t3<=floord(15*t2+15,16);t3++) {
      if ((t2 == 0) && (t3 == 0)) {
        for (t4=32*t1;t4<=32*t1+31;t4++) {
          sq[t4] = 0.0f;;
          for (t5=0;t5<=31;t5++) {
            for (t6=15*t5;t6<=15*t5+15;t6++) {
              sq[t4] += ((R[t5][(-15*t5+t6)][t4] - mean[t4]) * (R[t5][(-15*t5+t6)][t4] - mean[t4]));;
            }
          }
        }
      }
      if ((t2 == 15) && (t3 == 15)) {
        for (t4=32*t1;t4<=32*t1+31;t4++) {
          sq[t4] += ((R[511][15][t4] - mean[t4]) * (R[511][15][t4] - mean[t4]));;
          variance[t4] = (sq[t4] * (1.0f / 8192));;
          inv[t4] = (1.0f / sqrtf(variance[t4] + 1.0e-5f));;
          running_var[t4] = (((1.0f - 0.1f) * running_var[t4]) + (0.1f * (variance[t4] * (((float) 8192) / (8192 - 1)))));;
        }
      }
      if ((t2 >= 1) && (t3 <= 14)) {
        for (t4=32*t1;t4<=32*t1+31;t4++) {
          for (t5=max(ceild(512*t3-15,15),32*t2);t5<=min(floord(512*t3+511,15),32*t2+31);t5++) {
            for (t6=max(512*t3,15*t5);t6<=min(512*t3+511,15*t5+15);t6++) {
              sq[t4] += ((R[t5][(-15*t5+t6)][t4] - mean[t4]) * (R[t5][(-15*t5+t6)][t4] - mean[t4]));;
            }
          }
        }
      }
    }
  }
}
    }
    {
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    for (t5=0;t5<=15;t5++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        XN[16 * t4 + t5][t6] = ((R[t4][t5][t6] - mean[t6]) * inv[t6]);;
        Y[16 * t4 + t5][t6] = ((bn_gamma[t6] * XN[16 * t4 + t5][t6]) + bn_beta[t6]);;
      }
    }
  }
}
    }
}

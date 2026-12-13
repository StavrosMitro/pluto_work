#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

float I[32][18][18][64], W[3][3][64][64], bias[64];
float bn_gamma[64], bn_beta[64];
float O[512][16][64], R[8192][64], Y[8192][64], XN[8192][64];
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
        R[16 * t5 + 0][t7] = ((O[t5][0][t7] > 0.0f) ? O[t5][0][t7] : 0.0f);;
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
          R[16 * t5 + (t4-560)][t7] = ((O[t5][(t4-560)][t7] > 0.0f) ? O[t5][(t4-560)][t7] : 0.0f);;
        }
      }
    }
    for (t5=24*t3;t5<=min(511,24*t3+23);t5++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        R[16 * t5 + 15][t7] = ((O[t5][15][t7] > 0.0f) ? O[t5][15][t7] : 0.0f);;
        sum[t7] += R[16 * t5 + 0][t7];;
      }
      for (t6=576;t6<=590;t6++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          sum[t7] += R[16 * t5 + (t6-575)][t7];;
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
  for (t4=0;t4<=4;t4++) {
    if (t4 == 0) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        sq[t8] = 0.0f;;
        sq[t8] += ((R[0][t8] - mean[t8]) * (R[0][t8] - mean[t8]));;
      }
      for (t7=1;t7<=1823;t7++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          sq[t8] += ((R[t7][t8] - mean[t8]) * (R[t7][t8] - mean[t8]));;
        }
      }
    }
    if (t4 == 4) {
      for (t7=7296;t7<=8190;t7++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          sq[t8] += ((R[t7][t8] - mean[t8]) * (R[t7][t8] - mean[t8]));;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        running_mean[t8] = (((1.0f - 0.1f) * running_mean[t8]) + (0.1f * mean[t8]));;
        sq[t8] += ((R[8191][t8] - mean[t8]) * (R[8191][t8] - mean[t8]));;
        variance[t8] = (sq[t8] * (1.0f / 8192));;
      }
    }
    if ((t4 >= 1) && (t4 <= 3)) {
      for (t7=1824*t4;t7<=1824*t4+1823;t7++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          sq[t8] += ((R[t7][t8] - mean[t8]) * (R[t7][t8] - mean[t8]));;
        }
      }
    }
  }
  for (t5=32*t1;t5<=32*t1+31;t5++) {
    inv[t5] = (1.0f / sqrtf(variance[t5] + 1.0e-5f));;
  }
  for (t4=0;t4<=4;t4++) {
    if (t4 == 4) {
      for (t7=7296;t7<=8190;t7++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          XN[t7][t8] = ((R[t7][t8] - mean[t8]) * inv[t8]);;
          Y[t7][t8] = ((bn_gamma[t8] * XN[t7][t8]) + bn_beta[t8]);;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        XN[8191][t8] = ((R[8191][t8] - mean[t8]) * inv[t8]);;
        Y[8191][t8] = ((bn_gamma[t8] * XN[8191][t8]) + bn_beta[t8]);;
        running_var[t8] = (((1.0f - 0.1f) * running_var[t8]) + (0.1f * (variance[t8] * (((float) 8192) / (8192 - 1)))));;
      }
    }
    if (t4 <= 3) {
      for (t7=1824*t4;t7<=1824*t4+1823;t7++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          XN[t7][t8] = ((R[t7][t8] - mean[t8]) * inv[t8]);;
          Y[t7][t8] = ((bn_gamma[t8] * XN[t7][t8]) + bn_beta[t8]);;
        }
      }
    }
  }
}
    }
}

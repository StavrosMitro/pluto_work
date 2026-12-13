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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t10=32*t1;t10<=32*t1+31;t10++) {
    sq[t10] = 0.0f;;
  }
  for (t7=0;t7<=21;t7++) {
    for (t15=24*t7;t15<=min(511,24*t7+23);t15++) {
      for (t16=0;t16<=15;t16++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t18=lbv;t18<=ubv;t18++) {
          O[t15][t16][t18] = bias[t18];;
        }
      }
    }
  }
  for (t7=0;t7<=21;t7++) {
    for (t9=0;t9<=35;t9++) {
      if (t9 == 35) {
        for (t10=32*t1;t10<=32*t1+31;t10++) {
          for (t16=24*t7;t16<=min(511,24*t7+23);t16++) {
            for (t17=0;t17<=15;t17++) {
              for (t18=560;t18<=575;t18++) {
                O[t16][t17][t10] += (I[t16 / 16][(t16 % 16) + t18 / 192][t17 + t18 / 64 - 3 * (t18 / 192)][t18 % 64] * W[t18 / 192][t18 / 64 - 3 * (t18 / 192)][t18 % 64][t10]);;
              }
              R[16 * t16 + t17][t10] = ((O[t16][t17][t10] > 0.0f) ? O[t16][t17][t10] : 0.0f);;
            }
          }
        }
      }
      if (t9 <= 34) {
        for (t10=32*t1;t10<=32*t1+31;t10++) {
          for (t16=24*t7;t16<=min(511,24*t7+23);t16++) {
            for (t17=0;t17<=15;t17++) {
              for (t18=16*t9;t18<=16*t9+15;t18++) {
                O[t16][t17][t10] += (I[t16 / 16][(t16 % 16) + t18 / 192][t17 + t18 / 64 - 3 * (t18 / 192)][t18 % 64] * W[t18 / 192][t18 / 64 - 3 * (t18 / 192)][t18 % 64][t10]);;
              }
            }
          }
        }
      }
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t10=lbv;t10<=ubv;t10++) {
    sum[t10] = 0.0f;;
  }
  for (t7=0;t7<=21;t7++) {
    for (t9=ceild(45*t7-1,2);t9<=min(480,floord(45*t7+45,2));t9++) {
      for (t10=32*t1;t10<=32*t1+31;t10++) {
        for (t16=max(ceild(16*t9-15,15),24*t7);t16<=min(min(511,floord(16*t9+15,15)),24*t7+23);t16++) {
          for (t17=max(15*t16,16*t9);t17<=min(15*t16+15,16*t9+15);t17++) {
            sum[t10] += R[16 * t16 + (-15*t16+t17)][t10];;
          }
        }
      }
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t10=lbv;t10<=ubv;t10++) {
    mean[t10] = (sum[t10] * (1.0f / 8192));;
  }
  for (t10=32*t1;t10<=32*t1+31;t10++) {
    running_mean[t10] = (((1.0f - 0.1f) * running_mean[t10]) + (0.1f * mean[t10]));;
  }
  for (t7=0;t7<=341;t7++) {
    for (t15=24*t7;t15<=min(8191,24*t7+23);t15++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t18=lbv;t18<=ubv;t18++) {
        sq[t18] += ((R[t15][t18] - mean[t18]) * (R[t15][t18] - mean[t18]));;
      }
    }
  }
  for (t10=32*t1;t10<=32*t1+31;t10++) {
    variance[t10] = (sq[t10] * (1.0f / 8192));;
  }
  for (t10=32*t1;t10<=32*t1+31;t10++) {
    inv[t10] = (1.0f / sqrtf(variance[t10] + 1.0e-5f));;
  }
  for (t7=0;t7<=341;t7++) {
    for (t15=24*t7;t15<=min(8191,24*t7+23);t15++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t18=lbv;t18<=ubv;t18++) {
        XN[t15][t18] = ((R[t15][t18] - mean[t18]) * inv[t18]);;
        Y[t15][t18] = ((bn_gamma[t18] * XN[t15][t18]) + bn_beta[t18]);;
      }
    }
  }
  for (t10=32*t1;t10<=32*t1+31;t10++) {
    running_var[t10] = (((1.0f - 0.1f) * running_var[t10]) + (0.1f * (variance[t10] * (((float) 8192) / (8192 - 1)))));;
  }
}
}

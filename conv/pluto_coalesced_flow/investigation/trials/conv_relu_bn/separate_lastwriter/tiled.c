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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t11=32*t1;t11<=32*t1+31;t11++) {
    sq[t11] = 0.0f;;
  }
  for (t11=32*t1;t11<=32*t1+31;t11++) {
    sum[t11] = 0.0f;;
  }
  for (t8=0;t8<=21;t8++) {
    for (t17=24*t8;t17<=min(511,24*t8+23);t17++) {
      for (t18=0;t18<=15;t18++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          O[t17][t18][t20] = bias[t20];;
        }
      }
    }
  }
  for (t8=0;t8<=21;t8++) {
    for (t10=0;t10<=7;t10++) {
      if (t10 == 7) {
        for (t11=32*t1;t11<=32*t1+31;t11++) {
          for (t18=24*t8;t18<=min(511,24*t8+23);t18++) {
            for (t19=0;t19<=15;t19++) {
              for (t20=560;t20<=575;t20++) {
                O[t18][t19][t11] += (I[t18 / 16][(t18 % 16) + t20 / 192][t19 + t20 / 64 - 3 * (t20 / 192)][t20 % 64] * W[t20 / 192][t20 / 64 - 3 * (t20 / 192)][t20 % 64][t11]);;
              }
              R[16 * t18 + t19][t11] = ((O[t18][t19][t11] > 0.0f) ? O[t18][t19][t11] : 0.0f);;
            }
          }
        }
      }
      if (t10 <= 6) {
        for (t11=32*t1;t11<=32*t1+31;t11++) {
          for (t18=24*t8;t18<=min(511,24*t8+23);t18++) {
            for (t19=0;t19<=15;t19++) {
              for (t20=80*t10;t20<=80*t10+79;t20++) {
                O[t18][t19][t11] += (I[t18 / 16][(t18 % 16) + t20 / 192][t19 + t20 / 64 - 3 * (t20 / 192)][t20 % 64] * W[t20 / 192][t20 / 64 - 3 * (t20 / 192)][t20 % 64][t11]);;
              }
            }
          }
        }
      }
    }
  }
  for (t8=0;t8<=341;t8++) {
    for (t17=24*t8;t17<=min(8191,24*t8+23);t17++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t20=lbv;t20<=ubv;t20++) {
        sum[t20] += R[t17][t20];;
      }
    }
  }
  for (t11=32*t1;t11<=32*t1+31;t11++) {
    mean[t11] = (sum[t11] * (1.0f / 8192));;
  }
  for (t8=0;t8<=341;t8++) {
    if (t8 == 341) {
      for (t17=8184;t17<=8190;t17++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          sq[t20] += ((R[t17][t20] - mean[t20]) * (R[t17][t20] - mean[t20]));;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t20=lbv;t20<=ubv;t20++) {
        running_mean[t20] = (((1.0f - 0.1f) * running_mean[t20]) + (0.1f * mean[t20]));;
        sq[t20] += ((R[8191][t20] - mean[t20]) * (R[8191][t20] - mean[t20]));;
      }
    }
    if (t8 <= 340) {
      for (t17=24*t8;t17<=24*t8+23;t17++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          sq[t20] += ((R[t17][t20] - mean[t20]) * (R[t17][t20] - mean[t20]));;
        }
      }
    }
  }
  for (t11=32*t1;t11<=32*t1+31;t11++) {
    variance[t11] = (sq[t11] * (1.0f / 8192));;
    inv[t11] = (1.0f / sqrtf(variance[t11] + 1.0e-5f));;
  }
  for (t8=0;t8<=341;t8++) {
    for (t17=24*t8;t17<=min(8191,24*t8+23);t17++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t20=lbv;t20<=ubv;t20++) {
        XN[t17][t20] = ((R[t17][t20] - mean[t20]) * inv[t20]);;
      }
    }
  }
  for (t8=0;t8<=341;t8++) {
    if (t8 == 341) {
      for (t17=8184;t17<=8190;t17++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          Y[t17][t20] = ((bn_gamma[t20] * XN[t17][t20]) + bn_beta[t20]);;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t20=lbv;t20<=ubv;t20++) {
        Y[8191][t20] = ((bn_gamma[t20] * XN[8191][t20]) + bn_beta[t20]);;
        running_var[t20] = (((1.0f - 0.1f) * running_var[t20]) + (0.1f * (variance[t20] * (((float) 8192) / (8192 - 1)))));;
      }
    }
    if (t8 <= 340) {
      for (t17=24*t8;t17<=24*t8+23;t17++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          Y[t17][t20] = ((bn_gamma[t20] * XN[t17][t20]) + bn_beta[t20]);;
        }
      }
    }
  }
}
}

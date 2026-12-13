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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t4=0;t4<=8;t4++) {
    if (t4 == 0) {
      for (t5=32*t1;t5<=32*t1+31;t5++) {
        for (t6=0;t6<=15;t6++) {
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[t5][t6][t8] = bias[t8];;
            O[t5][t6][t8] += (I[t5 / 16][(t5 % 16) + 0 / 192][t6 + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t8]);;
          }
          for (t7=1;t7<=63;t7++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t5][t6][t8] += (I[t5 / 16][(t5 % 16) + t7 / 192][t6 + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
            }
          }
        }
      }
    }
    if (t4 == 8) {
      for (t5=32*t1;t5<=32*t1+31;t5++) {
        for (t6=0;t6<=15;t6++) {
          for (t7=512;t7<=574;t7++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t5][t6][t8] += (I[t5 / 16][(t5 % 16) + t7 / 192][t6 + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
            }
          }
          lbv=0;
          ubv=63;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[t5][t6][t8] += (I[t5 / 16][(t5 % 16) + 575 / 192][t6 + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t8]);;
            R[16 * t5 + t6][t8] = ((O[t5][t6][t8] > 0.0f) ? O[t5][t6][t8] : 0.0f);;
          }
        }
      }
    }
    if ((t4 >= 1) && (t4 <= 7)) {
      for (t5=32*t1;t5<=32*t1+31;t5++) {
        for (t6=0;t6<=15;t6++) {
          for (t7=64*t4;t7<=64*t4+63;t7++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t5][t6][t8] += (I[t5 / 16][(t5 % 16) + t7 / 192][t6 + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
            }
          }
        }
      }
    }
  }
}
    }
    {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t7=32*t1;t7<=32*t1+31;t7++) {
    sq[t7] = 0.0f;;
  }
  for (t7=32*t1;t7<=32*t1+31;t7++) {
    sum[t7] = 0.0f;;
  }
  for (t6=0;t6<=3;t6++) {
    for (t11=2728*t6;t11<=min(8191,2728*t6+2727);t11++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t12=lbv;t12<=ubv;t12++) {
        sum[t12] += R[t11][t12];;
      }
    }
  }
  for (t7=32*t1;t7<=32*t1+31;t7++) {
    mean[t7] = (sum[t7] * (1.0f / 8192));;
  }
  for (t6=0;t6<=3;t6++) {
    if (t6 == 3) {
      for (t11=8184;t11<=8190;t11++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t12=lbv;t12<=ubv;t12++) {
          sq[t12] += ((R[t11][t12] - mean[t12]) * (R[t11][t12] - mean[t12]));;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t12=lbv;t12<=ubv;t12++) {
        running_mean[t12] = (((1.0f - 0.1f) * running_mean[t12]) + (0.1f * mean[t12]));;
        sq[t12] += ((R[8191][t12] - mean[t12]) * (R[8191][t12] - mean[t12]));;
      }
    }
    if (t6 <= 2) {
      for (t11=2728*t6;t11<=2728*t6+2727;t11++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t12=lbv;t12<=ubv;t12++) {
          sq[t12] += ((R[t11][t12] - mean[t12]) * (R[t11][t12] - mean[t12]));;
        }
      }
    }
  }
  for (t7=32*t1;t7<=32*t1+31;t7++) {
    variance[t7] = (sq[t7] * (1.0f / 8192));;
    inv[t7] = (1.0f / sqrtf(variance[t7] + 1.0e-5f));;
    running_var[t7] = (((1.0f - 0.1f) * running_var[t7]) + (0.1f * (variance[t7] * (((float) 8192) / (8192 - 1)))));;
  }
}
    }
    {
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t1=0;t1<=255;t1++) {
  for (t3=32*t1;t3<=32*t1+31;t3++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      XN[t3][t4] = ((R[t3][t4] - mean[t4]) * inv[t4]);;
      Y[t3][t4] = ((bn_gamma[t4] * XN[t3][t4]) + bn_beta[t4]);;
    }
  }
}
    }
}

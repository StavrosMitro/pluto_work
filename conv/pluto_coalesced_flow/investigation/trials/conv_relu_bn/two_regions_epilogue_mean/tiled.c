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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t3=0;t3<=6;t3++) {
    for (t4=0;t4<=min(73,floord(75*t3+110,7));t4++) {
      if (t4 == 0) {
        for (t5=545;t5<=560;t5++) {
          for (t6=80*t3;t6<=min(511,80*t3+79);t6++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][(t5-545)][t8] = bias[t8];;
              O[t6][(t5-545)][t8] += (I[t6 / 16][(t6 % 16) + 0 / 192][(t5-545) + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t8]);;
            }
            for (t7=1;t7<=111;t7++) {
              lbv=32*t1;
              ubv=32*t1+31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t6][(t5-545)][t8] += (I[t6 / 16][(t6 % 16) + t7 / 192][(t5-545) + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
              }
            }
          }
        }
      }
      if ((t4 >= 1) && (t4 <= 5)) {
        for (t5=545;t5<=min(560,-t4+564);t5++) {
          for (t6=80*t3;t6<=min(511,80*t3+79);t6++) {
            for (t7=112*t4;t7<=min(575,112*t4+111);t7++) {
              lbv=32*t1;
              ubv=32*t1+31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t6][(t5-545)][t8] += (I[t6 / 16][(t6 % 16) + t7 / 192][(t5-545) + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
              }
            }
          }
        }
      }
      if ((t3 == 6) && (t4 == 73)) {
        for (t6=506;t6<=510;t6++) {
          for (t7=max(8176,15*t6+575);t7<=15*t6+590;t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] += R[16 * t6 + (-15*t6+t7-575)][t8];;
            }
          }
        }
        for (t7=8240;t7<=8254;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            sum[t8] += R[16 * 511 + (t7-8240)][t8];;
          }
        }
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          sum[t8] += R[16 * 511 + 15][t8];;
          mean[t8] = (sum[t8] * (1.0f / 8192));;
        }
      }
      if ((t3 <= floord(7*t4-29,75)) && (t4 >= 6) && (t4 <= 72)) {
        for (t6=max(ceild(112*t4-590,15),80*t3);t6<=min(floord(112*t4-464,15),80*t3+79);t6++) {
          for (t7=max(112*t4,15*t6+575);t7<=min(112*t4+111,15*t6+590);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] += R[16 * t6 + (-15*t6+t7-575)][t8];;
            }
          }
        }
      }
      if ((t3 == 0) && (t4 == 5)) {
        for (t7=560;t7<=574;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[0][15][t8] += (I[0 / 16][(0 % 16) + t7 / 192][15 + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
          }
        }
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          R[16 * 0 + 0][t8] = ((O[0][0][t8] > 0.0f) ? O[0][0][t8] : 0.0f);;
          sum[t8] = 0.0f;;
          O[0][15][t8] += (I[0 / 16][(0 % 16) + 575 / 192][15 + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t8]);;
        }
        for (t6=1;t6<=79;t6++) {
          for (t7=560;t7<=574;t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][15][t8] += (I[t6 / 16][(t6 % 16) + t7 / 192][15 + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
            }
          }
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[16 * t6 + 0][t8] = ((O[t6][0][t8] > 0.0f) ? O[t6][0][t8] : 0.0f);;
            O[t6][15][t8] += (I[t6 / 16][(t6 % 16) + 575 / 192][15 + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t8]);;
          }
        }
      }
      if ((t3 >= 1) && (t4 == 5)) {
        for (t6=80*t3;t6<=min(511,80*t3+79);t6++) {
          for (t7=560;t7<=574;t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][15][t8] += (I[t6 / 16][(t6 % 16) + t7 / 192][15 + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * W[t7 / 192][t7 / 64 - 3 * (t7 / 192)][t7 % 64][t8]);;
            }
          }
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[16 * t6 + 0][t8] = ((O[t6][0][t8] > 0.0f) ? O[t6][0][t8] : 0.0f);;
            O[t6][15][t8] += (I[t6 / 16][(t6 % 16) + 575 / 192][15 + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t8]);;
          }
        }
      }
      if (t4 == 5) {
        for (t5=561;t5<=min(575,t3+574);t5++) {
          for (t6=80*t3;t6<=min(511,80*t3+79);t6++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              R[16 * t6 + (t5-560)][t8] = ((O[t6][(t5-560)][t8] > 0.0f) ? O[t6][(t5-560)][t8] : 0.0f);;
            }
          }
        }
      }
      if ((t3 == 0) && (t4 == 5)) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          R[16 * 0 + 15][t8] = ((O[0][15][t8] > 0.0f) ? O[0][15][t8] : 0.0f);;
          sum[t8] += R[16 * 0 + 0][t8];;
        }
        for (t7=576;t7<=590;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            sum[t8] += R[16 * 0 + (t7-575)][t8];;
          }
        }
        for (t6=1;t6<=6;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[16 * t6 + 15][t8] = ((O[t6][15][t8] > 0.0f) ? O[t6][15][t8] : 0.0f);;
          }
          for (t7=15*t6+575;t7<=min(671,15*t6+590);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] += R[16 * t6 + (-15*t6+t7-575)][t8];;
            }
          }
        }
        for (t6=7;t6<=79;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[16 * t6 + 15][t8] = ((O[t6][15][t8] > 0.0f) ? O[t6][15][t8] : 0.0f);;
          }
        }
      }
    }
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

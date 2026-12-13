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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t3=0;t3<=9;t3++) {
    for (t4=0;t4<=min(79,floord(105*t3+176,13));t4++) {
      if (t4 == 0) {
        for (t5=545;t5<=560;t5++) {
          for (t6=56*t3;t6<=min(511,56*t3+55);t6++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][(t5-545)][t8] = bias[t8];;
              O[t6][(t5-545)][t8] += (I[t6 / 16][(t6 % 16) + 0 / 192][(t5-545) + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t8]);;
            }
            for (t7=1;t7<=103;t7++) {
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
          for (t6=56*t3;t6<=min(511,56*t3+55);t6++) {
            for (t7=104*t4;t7<=min(575,104*t4+103);t7++) {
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
      if ((t3 <= floord(13*t4-59,105)) && (t4 >= 6)) {
        for (t6=max(ceild(104*t4-590,15),56*t3);t6<=min(min(511,floord(104*t4-472,15)),56*t3+55);t6++) {
          for (t7=max(104*t4,15*t6+575);t7<=min(104*t4+103,15*t6+590);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] = (((t6 + (-15*t6+t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + R[t6][(-15*t6+t7-575)][t8]);;
            }
          }
        }
      }
      if (t4 == 5) {
        for (t6=56*t3;t6<=min(511,56*t3+55);t6++) {
          for (t7=520;t7<=574;t7++) {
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
            R[t6][0][t8] = ((O[t6][0][t8] > 0.0f) ? O[t6][0][t8] : 0.0f);;
            O[t6][15][t8] += (I[t6 / 16][(t6 % 16) + 575 / 192][15 + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t8]);;
          }
        }
      }
      if (t4 == 5) {
        for (t5=561;t5<=min(575,t3+574);t5++) {
          for (t6=56*t3;t6<=min(511,56*t3+55);t6++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              R[t6][(t5-560)][t8] = ((O[t6][(t5-560)][t8] > 0.0f) ? O[t6][(t5-560)][t8] : 0.0f);;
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
          R[0][15][t8] = ((O[0][15][t8] > 0.0f) ? O[0][15][t8] : 0.0f);;
          sum[t8] = (((0 + 0 >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + R[0][0][t8]);;
        }
        for (t7=576;t7<=590;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            sum[t8] = (((0 + (t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + R[0][(t7-575)][t8]);;
          }
        }
        for (t6=1;t6<=3;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[t6][15][t8] = ((O[t6][15][t8] > 0.0f) ? O[t6][15][t8] : 0.0f);;
          }
          for (t7=15*t6+575;t7<=min(623,15*t6+590);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] = (((t6 + (-15*t6+t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + R[t6][(-15*t6+t7-575)][t8]);;
            }
          }
        }
        for (t6=4;t6<=55;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[t6][15][t8] = ((O[t6][15][t8] > 0.0f) ? O[t6][15][t8] : 0.0f);;
          }
        }
      }
    }
  }
}
    }
    for (int k = 0; k < 64; ++k)
        mean[k] = sum[k] * (1.0f / 8192);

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

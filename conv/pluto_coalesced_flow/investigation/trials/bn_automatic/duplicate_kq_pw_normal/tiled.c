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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t3=0;t3<=7;t3++) {
    for (t4=ceild(16*t3-14,15);t4<=floord(55*t3+91,7);t4++) {
      if (t3 == t4-1) {
        for (t5=560;t5<=575;t5++) {
          for (t6=64*t3;t6<=60*t3+59;t6++) {
            for (t7=120*t3+120;t7<=120*t3+239;t7++) {
              lbv=32*t1;
              ubv=32*t1+31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t6][(t5-560)][t8] += (I[t6 / 16][(t6 % 16) + (-2*t6+t7) / 192][(t5-560) + (-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64] * W[(-2*t6+t7) / 192][(-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64][t8]);;
              }
            }
          }
          for (t6=60*t3+60;t6<=64*t3+63;t6++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][(t5-560)][t8] = bias[t8];;
              O[t6][(t5-560)][t8] += (I[t6 / 16][(t6 % 16) + 0 / 192][(t5-560) + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t8]);;
            }
            for (t7=2*t6+1;t7<=120*t3+239;t7++) {
              lbv=32*t1;
              ubv=32*t1+31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t6][(t5-560)][t8] += (I[t6 / 16][(t6 % 16) + (-2*t6+t7) / 192][(t5-560) + (-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64] * W[(-2*t6+t7) / 192][(-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64][t8]);;
              }
            }
          }
        }
      }
      if (t3 == t4) {
        for (t5=560;t5<=575;t5++) {
          for (t6=64*t3;t6<=60*t3+59;t6++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][(t5-560)][t8] = bias[t8];;
              O[t6][(t5-560)][t8] += (I[t6 / 16][(t6 % 16) + 0 / 192][(t5-560) + 0 / 64 - 3 * (0 / 192)][0 % 64] * W[0 / 192][0 / 64 - 3 * (0 / 192)][0 % 64][t8]);;
            }
            for (t7=2*t6+1;t7<=120*t3+119;t7++) {
              lbv=32*t1;
              ubv=32*t1+31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t6][(t5-560)][t8] += (I[t6 / 16][(t6 % 16) + (-2*t6+t7) / 192][(t5-560) + (-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64] * W[(-2*t6+t7) / 192][(-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64][t8]);;
              }
            }
          }
        }
      }
      if ((t3 == 7) && (t4 == 13)) {
        for (t5=560;t5<=575;t5++) {
          for (t6=448;t6<=492;t6++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              R[t6][(t5-560)][t8] = ((O[t6][(t5-560)][t8] > 0.0f) ? O[t6][(t5-560)][t8] : 0.0f);;
            }
          }
          for (t6=493;t6<=510;t6++) {
            for (t7=1560;t7<=2*t6+575;t7++) {
              lbv=32*t1;
              ubv=32*t1+31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t6][(t5-560)][t8] += (I[t6 / 16][(t6 % 16) + (-2*t6+t7) / 192][(t5-560) + (-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64] * W[(-2*t6+t7) / 192][(-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64][t8]);;
              }
            }
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              R[t6][(t5-560)][t8] = ((O[t6][(t5-560)][t8] > 0.0f) ? O[t6][(t5-560)][t8] : 0.0f);;
            }
          }
          for (t7=1560;t7<=1596;t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[511][(t5-560)][t8] += (I[511 / 16][(511 % 16) + (t7-1022) / 192][(t5-560) + (t7-1022) / 64 - 3 * ((t7-1022) / 192)][(t7-1022) % 64] * W[(t7-1022) / 192][(t7-1022) / 64 - 3 * ((t7-1022) / 192)][(t7-1022) % 64][t8]);;
            }
          }
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[511][(t5-560)][t8] += (I[511 / 16][(511 % 16) + 575 / 192][(t5-560) + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t8]);;
            R[511][(t5-560)][t8] = ((O[511][(t5-560)][t8] > 0.0f) ? O[511][(t5-560)][t8] : 0.0f);;
          }
        }
      }
      if ((t3 <= floord(15*t4-16,16)) && (t3 >= ceild(15*t4-87,16)) && (t4 <= 12)) {
        for (t5=560;t5<=574;t5++) {
          for (t6=max(64*t3,60*t4-287);t6<=64*t3+63;t6++) {
            for (t7=120*t4;t7<=min(120*t4+119,2*t6+575);t7++) {
              lbv=32*t1;
              ubv=32*t1+31;
#pragma ivdep
#pragma vector always
              for (t8=lbv;t8<=ubv;t8++) {
                O[t6][(t5-560)][t8] += (I[t6 / 16][(t6 % 16) + (-2*t6+t7) / 192][(t5-560) + (-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64] * W[(-2*t6+t7) / 192][(-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64][t8]);;
              }
            }
          }
        }
      }
      if ((t3 <= floord(15*t4-16,16)) && (t3 >= max(ceild(t4-3,8),ceild(15*t4-87,16))) && (t4 <= 12)) {
        for (t6=max(64*t3,60*t4-287);t6<=64*t3+63;t6++) {
          for (t7=120*t4;t7<=min(120*t4+119,2*t6+575);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][15][t8] += (I[t6 / 16][(t6 % 16) + (-2*t6+t7) / 192][15 + (-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64] * W[(-2*t6+t7) / 192][(-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64][t8]);;
            }
          }
        }
      }
      if ((t3 <= 6) && (t4 == 13)) {
        for (t5=560;t5<=574;t5++) {
          for (t6=64*t3;t6<=64*t3+63;t6++) {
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
      if ((t3 >= 2) && (t3 <= 6) && (t4 == 13)) {
        for (t6=64*t3;t6<=64*t3+63;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[t6][15][t8] = ((O[t6][15][t8] > 0.0f) ? O[t6][15][t8] : 0.0f);;
          }
        }
      }
      if ((t3 == 0) && (t4 == 13)) {
        for (t6=0;t6<=63;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[t6][15][t8] = ((O[t6][15][t8] > 0.0f) ? O[t6][15][t8] : 0.0f);;
          }
        }
      }
      if ((t3 <= min(floord(t4-4,8),floord(15*t4-88,16))) && (t4 <= 12)) {
        for (t6=max(64*t3,8*t4-39);t6<=min(64*t3+63,8*t4-31);t6++) {
          for (t7=max(120*t4,15*t6+575);t7<=min(120*t4+119,15*t6+590);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] = (((t6 + (-15*t6+t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[t6][(-15*t6+t7-575)][t8] > 0.0f) ? O[t6][(-15*t6+t7-575)][t8] : 0.0f));;
            }
          }
        }
      }
      if ((t3 <= floord(t4-4,8)) && (t4 >= 14)) {
        for (t6=max(64*t3,8*t4-39);t6<=min(64*t3+63,8*t4-31);t6++) {
          for (t7=max(120*t4,15*t6+575);t7<=min(120*t4+119,15*t6+590);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] = (((t6 + (-15*t6+t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[t6][(-15*t6+t7-575)][t8] > 0.0f) ? O[t6][(-15*t6+t7-575)][t8] : 0.0f));;
            }
          }
        }
      }
      if ((t3 == 0) && (t4 == 4)) {
        for (t7=480;t7<=574;t7++) {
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
          O[0][15][t8] += (I[0 / 16][(0 % 16) + 575 / 192][15 + 575 / 64 - 3 * (575 / 192)][575 % 64] * W[575 / 192][575 / 64 - 3 * (575 / 192)][575 % 64][t8]);;
          sum[t8] = (((0 + 0 >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[0][0][t8] > 0.0f) ? O[0][0][t8] : 0.0f));;
        }
        for (t7=576;t7<=590;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            sum[t8] = (((0 + (t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[0][(t7-575)][t8] > 0.0f) ? O[0][(t7-575)][t8] : 0.0f));;
          }
        }
        for (t7=480;t7<=577;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            O[1][15][t8] += (I[1 / 16][(1 % 16) + (t7-2) / 192][15 + (t7-2) / 64 - 3 * ((t7-2) / 192)][(t7-2) % 64] * W[(t7-2) / 192][(t7-2) / 64 - 3 * ((t7-2) / 192)][(t7-2) % 64][t8]);;
          }
        }
        for (t7=590;t7<=599;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            sum[t8] = (((1 + (t7-590) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[1][(t7-590)][t8] > 0.0f) ? O[1][(t7-590)][t8] : 0.0f));;
          }
        }
        for (t6=2;t6<=63;t6++) {
          for (t7=480;t7<=min(599,2*t6+575);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][15][t8] += (I[t6 / 16][(t6 % 16) + (-2*t6+t7) / 192][15 + (-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64] * W[(-2*t6+t7) / 192][(-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64][t8]);;
            }
          }
        }
      }
      if ((t3 == 0) && (t4 == 5)) {
        for (t6=1;t6<=9;t6++) {
          for (t7=max(600,15*t6+575);t7<=min(719,15*t6+590);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] = (((t6 + (-15*t6+t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[t6][(-15*t6+t7-575)][t8] > 0.0f) ? O[t6][(-15*t6+t7-575)][t8] : 0.0f));;
            }
          }
        }
        for (t6=13;t6<=63;t6++) {
          for (t7=600;t7<=2*t6+575;t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              O[t6][15][t8] += (I[t6 / 16][(t6 % 16) + (-2*t6+t7) / 192][15 + (-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64] * W[(-2*t6+t7) / 192][(-2*t6+t7) / 64 - 3 * ((-2*t6+t7) / 192)][(-2*t6+t7) % 64][t8]);;
            }
          }
        }
      }
      if ((t3 == 1) && (t4 == 13)) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          R[64][15][t8] = ((O[64][15][t8] > 0.0f) ? O[64][15][t8] : 0.0f);;
        }
        for (t6=65;t6<=67;t6++) {
          for (t7=max(1560,15*t6+575);t7<=15*t6+590;t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] = (((t6 + (-15*t6+t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[t6][(-15*t6+t7-575)][t8] > 0.0f) ? O[t6][(-15*t6+t7-575)][t8] : 0.0f));;
            }
          }
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[t6][15][t8] = ((O[t6][15][t8] > 0.0f) ? O[t6][15][t8] : 0.0f);;
          }
        }
        for (t7=1595;t7<=1596;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            sum[t8] = (((68 + (t7-1595) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[68][(t7-1595)][t8] > 0.0f) ? O[68][(t7-1595)][t8] : 0.0f));;
          }
        }
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          sum[t8] = (((68 + 2 >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[68][2][t8] > 0.0f) ? O[68][2][t8] : 0.0f));;
          R[68][15][t8] = ((O[68][15][t8] > 0.0f) ? O[68][15][t8] : 0.0f);;
        }
        for (t7=1598;t7<=1610;t7++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            sum[t8] = (((68 + (t7-1595) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[68][(t7-1595)][t8] > 0.0f) ? O[68][(t7-1595)][t8] : 0.0f));;
          }
        }
        for (t6=69;t6<=73;t6++) {
          lbv=32*t1;
          ubv=32*t1+31;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            R[t6][15][t8] = ((O[t6][15][t8] > 0.0f) ? O[t6][15][t8] : 0.0f);;
          }
          for (t7=15*t6+575;t7<=min(1679,15*t6+590);t7++) {
            lbv=32*t1;
            ubv=32*t1+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              sum[t8] = (((t6 + (-15*t6+t7-575) >= 1 ? 0 : 1) ? 0.0f : sum[t8]) + ((O[t6][(-15*t6+t7-575)][t8] > 0.0f) ? O[t6][(-15*t6+t7-575)][t8] : 0.0f));;
            }
          }
        }
        for (t6=74;t6<=127;t6++) {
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

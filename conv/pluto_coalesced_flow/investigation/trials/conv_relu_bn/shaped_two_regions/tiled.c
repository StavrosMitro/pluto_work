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
for (t1=0;t1<=15;t1++) {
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
      for (t7=1;t7<=574;t7++) {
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
        R[t5][t6][t8] = ((O[t5][t6][t8] > 0.0f) ? O[t5][t6][t8] : 0.0f);;
      }
    }
  }
}
    }
    {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=193;t2++) {
    if (t2 == 0) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        sum[t5] = 0.0f;;
        sum[t5] += R[0][0][t5];;
      }
      for (t4=1;t4<=15;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sum[t5] += R[0][t4][t5];;
        }
      }
    }
    if (t2 == 62) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        sq[t5] = 0.0f;;
        sum[t5] += R[496][0][t5];;
      }
      for (t4=1;t4<=15;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sum[t5] += R[496][t4][t5];;
        }
      }
    }
    for (t3=max(1,8*t2);t3<=min(495,8*t2+7);t3++) {
      for (t4=0;t4<=15;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sum[t5] += R[t3][t4][t5];;
        }
      }
    }
    for (t3=max(497,8*t2);t3<=min(510,8*t2+7);t3++) {
      for (t4=0;t4<=15;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sum[t5] += R[t3][t4][t5];;
        }
      }
    }
    for (t3=max(512,8*t2);t3<=min(1021,8*t2+7);t3++) {
      for (t4=15;t4<=30;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((R[(t3-511)][(t4-15)][t5] - mean[t5]) * (R[(t3-511)][(t4-15)][t5] - mean[t5]));;
        }
      }
    }
    if (t2 == 63) {
      for (t4=0;t4<=14;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sum[t5] += R[511][t4][t5];;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        sum[t5] += R[511][15][t5];;
        mean[t5] = (sum[t5] * (1.0f / 8192));;
        running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * mean[t5]));;
        sq[t5] += ((R[0][0][t5] - mean[t5]) * (R[0][0][t5] - mean[t5]));;
      }
      for (t4=16;t4<=30;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((R[0][(t4-15)][t5] - mean[t5]) * (R[0][(t4-15)][t5] - mean[t5]));;
        }
      }
    }
    if (t2 == 127) {
      for (t4=15;t4<=29;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          sq[t5] += ((R[511][(t4-15)][t5] - mean[t5]) * (R[511][(t4-15)][t5] - mean[t5]));;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        sq[t5] += ((R[511][15][t5] - mean[t5]) * (R[511][15][t5] - mean[t5]));;
        variance[t5] = (sq[t5] * (1.0f / 8192));;
        inv[t5] = (1.0f / sqrtf(variance[t5] + 1.0e-5f));;
        XN[16 * 0 + 0][t5] = ((R[0][0][t5] - mean[t5]) * inv[t5]);;
        running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) + (0.1f * (variance[t5] * (((float) 8192) / (8192 - 1)))));;
      }
      for (t4=31;t4<=541;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          XN[16 * (t4-30) + 0][t5] = ((R[(t4-30)][0][t5] - mean[t5]) * inv[t5]);;
        }
      }
    }
    for (t3=max(1023,8*t2);t3<=min(1036,8*t2+7);t3++) {
      for (t4=30;t4<=541;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          XN[16 * (t4-30) + (t3-1022)][t5] = ((R[(t4-30)][(t3-1022)][t5] - mean[t5]) * inv[t5]);;
        }
      }
    }
    if (t2 == 129) {
      for (t4=30;t4<=45;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          XN[16 * (t4-30) + 15][t5] = ((R[(t4-30)][15][t5] - mean[t5]) * inv[t5]);;
          Y[16 * 0 + (t4-30)][t5] = ((bn_gamma[t5] * XN[16 * 0 + (t4-30)][t5]) + bn_beta[t5]);;
        }
      }
      for (t4=46;t4<=541;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          XN[16 * (t4-30) + 15][t5] = ((R[(t4-30)][15][t5] - mean[t5]) * inv[t5]);;
        }
      }
    }
    for (t3=max(1038,8*t2);t3<=min(1548,8*t2+7);t3++) {
      for (t4=t3-1007;t4<=t3-992;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          Y[16 * (t3-1037) + (-t3+t4+1007)][t5] = ((bn_gamma[t5] * XN[16 * (t3-1037) + (-t3+t4+1007)][t5]) + bn_beta[t5]);;
        }
      }
    }
  }
}
    }
}

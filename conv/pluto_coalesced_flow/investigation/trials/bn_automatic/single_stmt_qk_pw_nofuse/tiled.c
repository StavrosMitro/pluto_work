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
for (t2=0;t2<=15;t2++) {
  for (t5=0;t5<=7;t5++) {
    for (t6=32*t2;t6<=32*t2+31;t6++) {
      for (t7=0;t7<=15;t7++) {
        for (t8=8*t5;t8<=8*t5+7;t8++) {
          O[t6][t7][t8] = bias[t8];;
        }
      }
    }
  }
}
for (t2=0;t2<=15;t2++) {
  for (t6=32*t2;t6<=32*t2+31;t6++) {
    for (t7=0;t7<=15;t7++) {
      for (t8=0;t8<=574;t8++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          O[t6][t7][t9] += (I[t6 / 16][(t6 % 16) + t8 / 192][t7 + t8 / 64 - 3 * (t8 / 192)][t8 % 64] * W[t8 / 192][t8 / 64 - 3 * (t8 / 192)][t8 % 64][t9]);;
        }
      }
    }
  }
}
for (t3=0;t3<=1;t3++) {
  for (t4=0;t4<=5;t4++) {
    for (t5=15*t4;t5<=min(87,15*t4+15);t5++) {
      for (t6=32*t3;t6<=32*t3+31;t6++) {
        for (t7=max(ceild(88*t5-15,15),88*t4);t7<=min(min(511,floord(88*t5+87,15)),88*t4+87);t7++) {
          for (t8=max(88*t5,15*t7);t8<=min(88*t5+87,15*t7+15);t8++) {
            sum[t6] = (((t7 + (-15*t7+t8) >= 1 ? 0 : 1) ? 0.0f : sum[t6]) + (R[t7][(-15*t7+t8)][t6] = (((O[t7][(-15*t7+t8)][t6] += (I[t7 / 16][(t7 % 16) + 2][(-15*t7+t8) + 2][63] * W[2][2][63][t6])) > 0.0f) ? O[t7][(-15*t7+t8)][t6] : 0.0f)));;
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
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * mean[t5]));;
  }
}
for (t2=0;t2<=1;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    sq[t5] = 0.0f;;
  }
}
for (t2=0;t2<=1;t2++) {
  for (t3=0;t3<=3;t3++) {
    for (t4=15*t3;t4<=15*t3+15;t4++) {
      for (t5=max(ceild(128*t4-15,15),128*t3);t5<=min(floord(128*t4+127,15),128*t3+127);t5++) {
        for (t6=max(128*t4,15*t5);t6<=min(128*t4+127,15*t5+15);t6++) {
          lbv=32*t2;
          ubv=32*t2+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            sq[t7] += ((R[t5][(-15*t5+t6)][t7] - mean[t7]) * (R[t5][(-15*t5+t6)][t7] - mean[t7]));;
          }
        }
      }
    }
  }
}
for (t2=0;t2<=1;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    variance[t5] = (sq[t5] * (1.0f / 8192));;
  }
}
for (t2=0;t2<=1;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    inv[t5] = (1.0f / sqrtf(variance[t5] + 1.0e-5f));;
  }
}
for (t2=0;t2<=1;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) + (0.1f * (variance[t5] * (((float) 8192) / (8192 - 1)))));;
  }
}
    }
    {
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=15;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    for (t6=0;t6<=15;t6++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        XN[16 * t5 + t6][t7] = ((R[t5][t6][t7] - mean[t7]) * inv[t7]);;
      }
    }
  }
}
for (t2=0;t2<=15;t2++) {
  for (t5=32*t2;t5<=32*t2+31;t5++) {
    for (t6=0;t6<=15;t6++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        Y[16 * t5 + t6][t7] = ((bn_gamma[t7] * XN[16 * t5 + t6][t7]) + bn_beta[t7]);;
      }
    }
  }
}
    }
}

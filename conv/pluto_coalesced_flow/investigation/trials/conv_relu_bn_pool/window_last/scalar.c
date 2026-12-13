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

float P[256][8][64];
int PI[256][8][64];

void forward_block(void)
{
    {
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=5;t2++) {
    for (t3=15*t2;t3<=min(87,15*t2+15);t3++) {
      for (t4=0;t4<=1;t4++) {
        if (t4 == 0) {
          for (t5=32*t1;t5<=32*t1+31;t5++) {
            for (t6=max(ceild(88*t3-15,15),88*t2);t6<=min(min(511,floord(88*t3+87,15)),88*t2+87);t6++) {
              for (t7=max(88*t3,15*t6);t7<=min(88*t3+87,15*t6+15);t7++) {
                O[t6][(-15*t6+t7)][t5] = bias[t5];;
                for (t8=0;t8<=511;t8++) {
                  O[t6][(-15*t6+t7)][t5] += (I[t6 / 16][(t6 % 16) + t8 / 192][(-15*t6+t7) + t8 / 64 - 3 * (t8 / 192)][t8 % 64] * W[t8 / 192][t8 / 64 - 3 * (t8 / 192)][t8 % 64][t5]);;
                }
              }
            }
          }
        }
        if (t4 == 1) {
          for (t5=32*t1;t5<=32*t1+31;t5++) {
            for (t6=max(ceild(88*t3-15,15),88*t2);t6<=min(min(511,floord(88*t3+87,15)),88*t2+87);t6++) {
              for (t7=max(88*t3,15*t6);t7<=min(88*t3+87,15*t6+15);t7++) {
                for (t8=512;t8<=574;t8++) {
                  O[t6][(-15*t6+t7)][t5] += (I[t6 / 16][(t6 % 16) + t8 / 192][(-15*t6+t7) + t8 / 64 - 3 * (t8 / 192)][t8 % 64] * W[t8 / 192][t8 / 64 - 3 * (t8 / 192)][t8 % 64][t5]);;
                }
                sum[t5] = (((t6 + (-15*t6+t7) >= 1 ? 0 : 1) ? 0.0f : sum[t5]) + (R[t6][(-15*t6+t7)][t5] = (((O[t6][(-15*t6+t7)][t5] += (I[t6 / 16][(t6 % 16) + 2][(-15*t6+t7) + 2][63] * W[2][2][63][t5])) > 0.0f) ? O[t6][(-15*t6+t7)][t5] : 0.0f)));;
              }
            }
          }
        }
      }
    }
  }
}
    }
    {
  int t1, t2;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t2=lbv;t2<=ubv;t2++) {
    mean[t2] = (sum[t2] * (1.0f / 8192));;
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
#pragma scop
    for (int p = 0; p < 256; ++p)
        for (int x = 0; x < 8; ++x)
            for (int k = 0; k < 64; ++k) {
                XN[32*p + 16*0 + 2*x + 0][k] = (R[2*p + 0][2*x + 0][k] - mean[k]) * inv[k];
                Y[32*p + 16*0 + 2*x + 0][k] = bn_gamma[k] * XN[32*p + 16*0 + 2*x + 0][k] + bn_beta[k];
                XN[32*p + 16*0 + 2*x + 1][k] = (R[2*p + 0][2*x + 1][k] - mean[k]) * inv[k];
                Y[32*p + 16*0 + 2*x + 1][k] = bn_gamma[k] * XN[32*p + 16*0 + 2*x + 1][k] + bn_beta[k];
                XN[32*p + 16*1 + 2*x + 0][k] = (R[2*p + 1][2*x + 0][k] - mean[k]) * inv[k];
                Y[32*p + 16*1 + 2*x + 0][k] = bn_gamma[k] * XN[32*p + 16*1 + 2*x + 0][k] + bn_beta[k];
                XN[32*p + 16*1 + 2*x + 1][k] = (R[2*p + 1][2*x + 1][k] - mean[k]) * inv[k];
                Y[32*p + 16*1 + 2*x + 1][k] = bn_gamma[k] * XN[32*p + 16*1 + 2*x + 1][k] + bn_beta[k];
                P[p][x][k] = Y[32*p + 16*0 + 2*x + 0][k];
                PI[p][x][k] = 0;
                PI[p][x][k] = Y[32*p + 16*0 + 2*x + 1][k] > P[p][x][k] ? 1 : PI[p][x][k];
                P[p][x][k] = Y[32*p + 16*0 + 2*x + 1][k] > P[p][x][k] ? Y[32*p + 16*0 + 2*x + 1][k] : P[p][x][k];
                PI[p][x][k] = Y[32*p + 16*1 + 2*x + 0][k] > P[p][x][k] ? 2 : PI[p][x][k];
                P[p][x][k] = Y[32*p + 16*1 + 2*x + 0][k] > P[p][x][k] ? Y[32*p + 16*1 + 2*x + 0][k] : P[p][x][k];
                PI[p][x][k] = Y[32*p + 16*1 + 2*x + 1][k] > P[p][x][k] ? 3 : PI[p][x][k];
                P[p][x][k] = Y[32*p + 16*1 + 2*x + 1][k] > P[p][x][k] ? Y[32*p + 16*1 + 2*x + 1][k] : P[p][x][k];
            }
#pragma endscop
    }
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][64][16][16];
float Y[32][64][16][16];
float Xnorm[32][64][16][16];
float DY[32][64][16][16];
float DX[32][64][16][16];
float DXnorm[32][64][16][16];
float bn_gamma[64];
float bn_beta[64];
float bn_mean[64];
float bn_var[64];
float running_mean[64];
float running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float invstd[64];
float DG[64];
float DB[64];
float S1[64];
float S2[64];
void kernel(void){
  int s1, s2, s3, s4, s5, s6, s7, s8;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=15;t2++) {
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_sqsum[t5] = 0.0f;;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_sum[t5] = 0.0f;;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=0;t7<=31;t7++) {
      for (t9=0;t9<=15;t9++) {
        for (t11=0;t11<=15;t11++) {
          bn_sum[t5] += I[t7][t5][t9][t11];;
        }
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_mean[t5] = (bn_sum[t5] * (1.0f / 8192));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * bn_mean[t5]));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=31;t7<=62;t7++) {
      for (t9=15;t9<=30;t9++) {
        for (t11=15;t11<=30;t11++) {
          bn_sqsum[t5] += ((I[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]) * (I[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]));;
        }
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_var[t5] = (bn_sqsum[t5] * (1.0f / 8192));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    invstd[t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    Xnorm[0][t5][0][0] = ((I[0][t5][0][0] - bn_mean[t5]) * invstd[t5]);;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    Y[0][t5][0][0] = ((bn_gamma[t5] * Xnorm[0][t5][0][0]) + bn_beta[t5]);;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=31;t7<=61;t7++) {
      Xnorm[t7 - 30][t5][0][0] = ((I[t7 - 30][t5][0][0] - bn_mean[t5]) * invstd[t5]);;
      Y[t7 - 30][t5][0][0] = ((bn_gamma[t5] * Xnorm[t7 - 30][t5][0][0]) + bn_beta[t5]);;
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=31;t7<=45;t7++) {
      for (t9=30;t9<=61;t9++) {
        Xnorm[t9 - 30][t5][0][t7 - 30] = ((I[t9 - 30][t5][0][t7 - 30] - bn_mean[t5]) * invstd[t5]);;
        Y[t9 - 30][t5][0][t7 - 30] = ((bn_gamma[t5] * Xnorm[t9 - 30][t5][0][t7 - 30]) + bn_beta[t5]);;
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=63;t7<=77;t7++) {
      for (t9=30;t9<=45;t9++) {
        for (t11=30;t11<=61;t11++) {
          Xnorm[t11 - 30][t5][t7 - 62][t9 - 30] = ((I[t11 - 30][t5][t7 - 62][t9 - 30] - bn_mean[t5]) * invstd[t5]);;
          Y[t11 - 30][t5][t7 - 62][t9 - 30] = ((bn_gamma[t5] * Xnorm[t11 - 30][t5][t7 - 62][t9 - 30]) + bn_beta[t5]);;
        }
      }
    }
  }
}
}

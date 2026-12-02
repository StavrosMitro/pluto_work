
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))


float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void) {
  int s1, s2, s3, s4, s5, s6, s7;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=7;t2++) {
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    bn_sqsum[t5] = 0.0f;;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    bn_sum[t5] = 0.0f;;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=0;t7<=31;t7++) {
      for (t9=0;t9<=15;t9++) {
        for (t11=0;t11<=15;t11++) {
          bn_sum[t5] += R[t7][t5][t9][t11];;
        }
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    bn_mean[t5] = (bn_sum[t5] * (1.0f / 8192));;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    bn_running_mean[t5] = (((1.0f - 0.1f) * bn_running_mean[t5]) + (0.1f * bn_mean[t5]));;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=31;t7<=62;t7++) {
      for (t9=15;t9<=30;t9++) {
        for (t11=15;t11<=30;t11++) {
          bn_sqsum[t5] += ((R[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]) * (R[t7 - 31][t5][t9 - 15][t11 - 15] - bn_mean[t5]));;
        }
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    bn_var[t5] = (bn_sqsum[t5] * (1.0f / 8192));;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    bn_invstd[0][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    Xnorm[0][t5][0][0] = ((R[0][t5][0][0] - bn_mean[t5]) * bn_invstd[0][t5]);;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    Y[0][t5][0][0] = ((bn_gamma[t5] * Xnorm[0][t5][0][0]) + bn_beta[t5]);;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    bn_running_var[t5] = (((1.0f - 0.1f) * bn_running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=31;t7<=45;t7++) {
      Xnorm[0][t5][0][t7 - 30] = ((R[0][t5][0][t7 - 30] - bn_mean[t5]) * bn_invstd[0][t5]);;
      Y[0][t5][0][t7 - 30] = ((bn_gamma[t5] * Xnorm[0][t5][0][t7 - 30]) + bn_beta[t5]);;
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=31;t7<=45;t7++) {
      for (t9=30;t9<=45;t9++) {
        Xnorm[0][t5][t7 - 30][t9 - 30] = ((R[0][t5][t7 - 30][t9 - 30] - bn_mean[t5]) * bn_invstd[0][t5]);;
        Y[0][t5][t7 - 30][t9 - 30] = ((bn_gamma[t5] * Xnorm[0][t5][t7 - 30][t9 - 30]) + bn_beta[t5]);;
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=63;t7<=93;t7++) {
      bn_invstd[t7 - 62][t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
      for (t9=30;t9<=45;t9++) {
        for (t11=30;t11<=45;t11++) {
          Xnorm[t7 - 62][t5][t9 - 30][t11 - 30] = ((R[t7 - 62][t5][t9 - 30][t11 - 30] - bn_mean[t5]) * bn_invstd[t7 - 62][t5]);;
          Y[t7 - 62][t5][t9 - 30][t11 - 30] = ((bn_gamma[t5] * Xnorm[t7 - 62][t5][t9 - 30][t11 - 30]) + bn_beta[t5]);;
        }
      }
    }
  }
}
}

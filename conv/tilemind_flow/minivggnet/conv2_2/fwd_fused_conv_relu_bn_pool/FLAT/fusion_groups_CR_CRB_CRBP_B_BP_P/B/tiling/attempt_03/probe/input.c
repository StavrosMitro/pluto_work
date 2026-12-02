#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))


float I[32][64][326],W[64][64][3][3],bias[64],O[32][64][288],R[32][64][288];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void) {
  int s1, s2, s3, s4, s5, s6, s7;
 register int l0, u0;
#pragma scop



for (s1=0;s1<=63;s1++) {
  bn_sqsum[s1] = 0.0f;;
  bn_sum[s1] = 0.0f;;
  for (s2=0;s2<=31;s2++) {
    for (s3=0;s3<=15;s3++) {
      for (s4=0;s4<=15;s4++) {
        bn_sum[s1] += R[s2][s1][18 * s3 + s4];;
      }
    }
  }
  bn_mean[s1] = (bn_sum[s1] * (1.0f / 8192));;
  bn_running_mean[s1] = (((1.0f - 0.1f) * bn_running_mean[s1]) + (0.1f * bn_mean[s1]));;
  for (s2=31;s2<=62;s2++) {
    for (s3=15;s3<=30;s3++) {
      for (s4=15;s4<=30;s4++) {
        bn_sqsum[s1] += ((R[(s2-31)][s1][18 * (s3-15) + (s4-15)] - bn_mean[s1]) * (R[(s2-31)][s1][18 * (s3-15) + (s4-15)] - bn_mean[s1]));;
      }
    }
  }
  bn_var[s1] = (bn_sqsum[s1] * (1.0f / 8192));;
  bn_invstd[0][s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
  Xnorm[0][s1][0][0] = ((R[0][s1][18 * 0 + 0] - bn_mean[s1]) * bn_invstd[0][s1]);;
  Y[0][s1][0][0] = ((bn_gamma[s1] * Xnorm[0][s1][0][0]) + bn_beta[s1]);;
  bn_running_var[s1] = (((1.0f - 0.1f) * bn_running_var[s1]) + (0.1f * (bn_var[s1] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (s4=31;s4<=45;s4++) {
    Xnorm[0][s1][0][(s4-30)] = ((R[0][s1][18 * 0 + (s4-30)] - bn_mean[s1]) * bn_invstd[0][s1]);;
    Y[0][s1][0][(s4-30)] = ((bn_gamma[s1] * Xnorm[0][s1][0][(s4-30)]) + bn_beta[s1]);;
  }
  for (s3=31;s3<=45;s3++) {
    for (s4=30;s4<=45;s4++) {
      Xnorm[0][s1][(s3-30)][(s4-30)] = ((R[0][s1][18 * (s3-30) + (s4-30)] - bn_mean[s1]) * bn_invstd[0][s1]);;
      Y[0][s1][(s3-30)][(s4-30)] = ((bn_gamma[s1] * Xnorm[0][s1][(s3-30)][(s4-30)]) + bn_beta[s1]);;
    }
  }
  for (s2=63;s2<=93;s2++) {
    bn_invstd[(s2-62)][s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
    for (s3=30;s3<=45;s3++) {
      for (s4=30;s4<=45;s4++) {
        Xnorm[(s2-62)][s1][(s3-30)][(s4-30)] = ((R[(s2-62)][s1][18 * (s3-30) + (s4-30)] - bn_mean[s1]) * bn_invstd[(s2-62)][s1]);;
        Y[(s2-62)][s1][(s3-30)][(s4-30)] = ((bn_gamma[s1] * Xnorm[(s2-62)][s1][(s3-30)][(s4-30)]) + bn_beta[s1]);;
      }
    }
  }
}

#pragma endscop
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];
float R[32][64][16][16];
float bn_mean[64];
float bn_var[64];
float bn_gamma[64];
float bn_beta[64];
float bn_running_mean[64];
float bn_running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float bn_invstd[32][64];
float Xnorm[32][64][16][16];
float Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void)
{
  int s1;
  int s2;
  int s3;
  int s4;
  int s5;
  int s6;
  int s7;
  int s8;
  int s9;
  int s10;
  int s11;
  register int l0;
  register int u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  bn_sqsum[t2] = 0.0f;;
  bn_sum[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=15;t6++) {
      for (t8=0;t8<=15;t8++) {
        O[t4][t2][t6][t8] = bias[t2];;
      }
      for (t8=0;t8<=63;t8++) {
        for (t10=2*t8;t10<=2*t8+2;t10++) {
          for (t12=2*t8+2*t10;t12<=2*t8+2*t10+2;t12++) {
            for (t14=0;t14<=15;t14++) {
              O[t4][t2][t6][t14] += (I[t4][t8][t6 - 2 * t8 + t10][-2 * t8 - 2 * t10 + t12 + t14] * W[t2][t8][-2 * t8 + t10][-2 * t8 - 2 * t10 + t12]);;
            }
          }
        }
      }
      for (t8=0;t8<=15;t8++) {
        R[t4][t2][t6][t8] = ((O[t4][t2][t6][t8] > 0.0f) ? O[t4][t2][t6][t8] : 0.0f);;
        bn_sum[t2] += R[t4][t2][t6][t8];;
      }
    }
  }
  bn_mean[t2] = (bn_sum[t2] * (1.0f / 8192));;
  bn_running_mean[t2] = (((1.0f - 0.1f) * bn_running_mean[t2]) + (0.1f * bn_mean[t2]));;
  for (t4=31;t4<=62;t4++) {
    for (t6=15;t6<=30;t6++) {
      for (t8=15;t8<=30;t8++) {
        bn_sqsum[t2] += ((R[t4 - 31][t2][t6 - 15][t8 - 15] - bn_mean[t2]) * (R[t4 - 31][t2][t6 - 15][t8 - 15] - bn_mean[t2]));;
      }
    }
  }
  bn_var[t2] = (bn_sqsum[t2] * (1.0f / 8192));;
  bn_invstd[0][t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
  Xnorm[0][t2][0][0] = ((R[0][t2][0][0] - bn_mean[t2]) * bn_invstd[0][t2]);;
  Y[0][t2][0][0] = ((bn_gamma[t2] * Xnorm[0][t2][0][0]) + bn_beta[t2]);;
  bn_running_var[t2] = (((1.0f - 0.1f) * bn_running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (t4=31;t4<=45;t4++) {
    Xnorm[0][t2][0][t4 - 30] = ((R[0][t2][0][t4 - 30] - bn_mean[t2]) * bn_invstd[0][t2]);;
    Y[0][t2][0][t4 - 30] = ((bn_gamma[t2] * Xnorm[0][t2][0][t4 - 30]) + bn_beta[t2]);;
  }
  for (t4=31;t4<=45;t4++) {
    for (t6=30;t6<=45;t6++) {
      Xnorm[0][t2][t4 - 30][t6 - 30] = ((R[0][t2][t4 - 30][t6 - 30] - bn_mean[t2]) * bn_invstd[0][t2]);;
      Y[0][t2][t4 - 30][t6 - 30] = ((bn_gamma[t2] * Xnorm[0][t2][t4 - 30][t6 - 30]) + bn_beta[t2]);;
    }
  }
  for (t4=63;t4<=93;t4++) {
    bn_invstd[t4 - 62][t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
    for (t6=30;t6<=45;t6++) {
      for (t8=30;t8<=45;t8++) {
        Xnorm[t4 - 62][t2][t6 - 30][t8 - 30] = ((R[t4 - 62][t2][t6 - 30][t8 - 30] - bn_mean[t2]) * bn_invstd[t4 - 62][t2]);;
        Y[t4 - 62][t2][t6 - 30][t8 - 30] = ((bn_gamma[t2] * Xnorm[t4 - 62][t2][t6 - 30][t8 - 30]) + bn_beta[t2]);;
      }
    }
  }
}
}

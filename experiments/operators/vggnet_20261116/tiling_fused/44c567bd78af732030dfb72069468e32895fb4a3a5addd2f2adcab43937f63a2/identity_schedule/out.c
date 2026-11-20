#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][16][16][64];
float Y[32][16][16][64];
float Xnorm[32][16][16][64];
float DY[32][16][16][64];
float DX[32][16][16][64];
float DXnorm[32][16][16][64];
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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  bn_sqsum[t2] = 0.0f;;
  bn_sum[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=15;t6++) {
      for (t8=0;t8<=15;t8++) {
        bn_sum[t2] += I[t4][t6][t8][t2];;
      }
    }
  }
  bn_mean[t2] = (bn_sum[t2] * (1.0f / 8192));;
  running_mean[t2] = (((1.0f - 0.1f) * running_mean[t2]) + (0.1f * bn_mean[t2]));;
  for (t4=31;t4<=62;t4++) {
    for (t6=15;t6<=30;t6++) {
      for (t8=15;t8<=30;t8++) {
        bn_sqsum[t2] += ((I[t4 - 31][t6 - 15][t8 - 15][t2] - bn_mean[t2]) * (I[t4 - 31][t6 - 15][t8 - 15][t2] - bn_mean[t2]));;
      }
    }
  }
  bn_var[t2] = (bn_sqsum[t2] * (1.0f / 8192));;
  invstd[t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
  Xnorm[0][0][0][t2] = ((I[0][0][0][t2] - bn_mean[t2]) * invstd[t2]);;
  Y[0][0][0][t2] = ((bn_gamma[t2] * Xnorm[0][0][0][t2]) + bn_beta[t2]);;
  running_var[t2] = (((1.0f - 0.1f) * running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  for (t4=31;t4<=61;t4++) {
    Xnorm[t4 - 30][0][0][t2] = ((I[t4 - 30][0][0][t2] - bn_mean[t2]) * invstd[t2]);;
    Y[t4 - 30][0][0][t2] = ((bn_gamma[t2] * Xnorm[t4 - 30][0][0][t2]) + bn_beta[t2]);;
  }
  for (t4=31;t4<=45;t4++) {
    for (t6=30;t6<=61;t6++) {
      Xnorm[t6 - 30][0][t4 - 30][t2] = ((I[t6 - 30][0][t4 - 30][t2] - bn_mean[t2]) * invstd[t2]);;
      Y[t6 - 30][0][t4 - 30][t2] = ((bn_gamma[t2] * Xnorm[t6 - 30][0][t4 - 30][t2]) + bn_beta[t2]);;
    }
  }
  for (t4=63;t4<=77;t4++) {
    for (t6=30;t6<=45;t6++) {
      for (t8=30;t8<=61;t8++) {
        Xnorm[t8 - 30][t4 - 62][t6 - 30][t2] = ((I[t8 - 30][t4 - 62][t6 - 30][t2] - bn_mean[t2]) * invstd[t2]);;
        Y[t8 - 30][t4 - 62][t6 - 30][t2] = ((bn_gamma[t2] * Xnorm[t8 - 30][t4 - 62][t6 - 30][t2]) + bn_beta[t2]);;
      }
    }
  }
}
}

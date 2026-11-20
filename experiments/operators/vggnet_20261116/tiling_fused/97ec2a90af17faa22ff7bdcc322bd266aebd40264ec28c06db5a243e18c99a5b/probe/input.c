#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][32][32][32];
float Y[32][32][32][32];
float Xnorm[32][32][32][32];
float DY[32][32][32][32];
float DX[32][32][32][32];
float DXnorm[32][32][32][32];
float bn_gamma[32];
float bn_beta[32];
float bn_mean[32];
float bn_var[32];
float running_mean[32];
float running_var[32];
float bn_sum[32];
float bn_sqsum[32];
float invstd[32];
float DG[32];
float DB[32];
float S1[32];
float S2[32];
void kernel(void){
  int s1, s2, s3, s4, s5, s6, s7, s8;
 register int l0, u0;
#pragma scop



for (s1=0;s1<=31;s1++) {
  bn_sqsum[s1] = 0.0f;;
  bn_sum[s1] = 0.0f;;
  for (s3=0;s3<=31;s3++) {
    for (s4=0;s4<=31;s4++) {
      for (s5=0;s5<=31;s5++) {
        bn_sum[s1] += I[s3][s4][s5][s1];;
      }
    }
  }
  bn_mean[s1] = (bn_sum[s1] * (1.0f / 32768));;
  running_mean[s1] = (((1.0f - 0.1f) * running_mean[s1]) + (0.1f * bn_mean[s1]));;
  for (s3=0;s3<=31;s3++) {
    for (s4=0;s4<=31;s4++) {
      for (s5=0;s5<=31;s5++) {
        bn_sqsum[s1] += ((I[s3][s4][s5][s1] - bn_mean[s1]) * (I[s3][s4][s5][s1] - bn_mean[s1]));;
      }
    }
  }
  bn_var[s1] = (bn_sqsum[s1] * (1.0f / 32768));;
  invstd[s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
  for (s3=0;s3<=31;s3++) {
    for (s4=0;s4<=31;s4++) {
      l0=0;
      u0=31;
      for (s5=l0;s5<=u0;s5++) {
        Xnorm[s3][s4][s5][s1] = ((I[s3][s4][s5][s1] - bn_mean[s1]) * invstd[s1]);;
        Y[s3][s4][s5][s1] = ((bn_gamma[s1] * Xnorm[s3][s4][s5][s1]) + bn_beta[s1]);;
      }
    }
  }
  running_var[s1] = (((1.0f - 0.1f) * running_var[s1]) + (0.1f * (bn_var[s1] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}

#pragma endscop
}

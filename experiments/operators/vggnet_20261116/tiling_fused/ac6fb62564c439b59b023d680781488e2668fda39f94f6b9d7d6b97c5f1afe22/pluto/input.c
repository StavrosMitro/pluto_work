#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][1][1][512];
float Y[32][1][1][512];
float Xnorm[32][1][1][512];
float DY[32][1][1][512];
float DX[32][1][1][512];
float DXnorm[32][1][1][512];
float bn_gamma[512];
float bn_beta[512];
float bn_mean[512];
float bn_var[512];
float running_mean[512];
float running_var[512];
float bn_sum[512];
float bn_sqsum[512];
float invstd[512];
float DG[512];
float DB[512];
float S1[512];
float S2[512];
void kernel(void){
  int s1, s2, s3, s4, s5, s6;
 register int l0, u0;
#pragma scop



for (s1=0;s1<=511;s1++) {
  bn_sqsum[s1] = 0.0f;;
  bn_sum[s1] = 0.0f;;
  for (s2=0;s2<=31;s2++) {
    bn_sum[s1] += I[s2][0][0][s1];;
  }
  bn_mean[s1] = (bn_sum[s1] * (1.0f / 32));;
  running_mean[s1] = (((1.0f - 0.1f) * running_mean[s1]) + (0.1f * bn_mean[s1]));;
  for (s2=31;s2<=62;s2++) {
    bn_sqsum[s1] += ((I[(s2-31)][0][0][s1] - bn_mean[s1]) * (I[(s2-31)][0][0][s1] - bn_mean[s1]));;
  }
  bn_var[s1] = (bn_sqsum[s1] * (1.0f / 32));;
  invstd[s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
  Xnorm[0][0][0][s1] = ((I[0][0][0][s1] - bn_mean[s1]) * invstd[s1]);;
  Y[0][0][0][s1] = ((bn_gamma[s1] * Xnorm[0][0][0][s1]) + bn_beta[s1]);;
  running_var[s1] = (((1.0f - 0.1f) * running_var[s1]) + (0.1f * (bn_var[s1] * (((float) 32) / (((float) 32) - 1.0f)))));;
  for (s2=63;s2<=93;s2++) {
    Xnorm[(s2-62)][0][0][s1] = ((I[(s2-62)][0][0][s1] - bn_mean[s1]) * invstd[s1]);;
    Y[(s2-62)][0][0][s1] = ((bn_gamma[s1] * Xnorm[(s2-62)][0][0][s1]) + bn_beta[s1]);;
  }
}

#pragma endscop
}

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
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=511;t2++) {
  bn_sqsum[t2] = 0.0f;;
  bn_sum[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    bn_sum[t2] += I[t4][0][0][t2];;
  }
  bn_mean[t2] = (bn_sum[t2] * (1.0f / 32));;
  running_mean[t2] = (((1.0f - 0.1f) * running_mean[t2]) + (0.1f * bn_mean[t2]));;
  for (t4=31;t4<=62;t4++) {
    bn_sqsum[t2] += ((I[t4 - 31][0][0][t2] - bn_mean[t2]) * (I[t4 - 31][0][0][t2] - bn_mean[t2]));;
  }
  bn_var[t2] = (bn_sqsum[t2] * (1.0f / 32));;
  invstd[t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
  Xnorm[0][0][0][t2] = ((I[0][0][0][t2] - bn_mean[t2]) * invstd[t2]);;
  Y[0][0][0][t2] = ((bn_gamma[t2] * Xnorm[0][0][0][t2]) + bn_beta[t2]);;
  running_var[t2] = (((1.0f - 0.1f) * running_var[t2]) + (0.1f * (bn_var[t2] * (((float) 32) / (((float) 32) - 1.0f)))));;
  for (t4=63;t4<=93;t4++) {
    Xnorm[t4 - 62][0][0][t2] = ((I[t4 - 62][0][0][t2] - bn_mean[t2]) * invstd[t2]);;
    Y[t4 - 62][0][0][t2] = ((bn_gamma[t2] * Xnorm[t4 - 62][0][0][t2]) + bn_beta[t2]);;
  }
}
}

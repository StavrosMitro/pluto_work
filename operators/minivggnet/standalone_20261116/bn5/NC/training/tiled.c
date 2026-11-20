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
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t5=0;t5<=511;t5++) {
  bn_sqsum[t5] = 0.0f;;
}
for (t5=0;t5<=511;t5++) {
  bn_sum[t5] = 0.0f;;
}
for (t5=0;t5<=511;t5++) {
  for (t7=0;t7<=31;t7++) {
    bn_sum[t5] += I[t7][0][0][t5];;
  }
}
for (t5=0;t5<=511;t5++) {
  bn_mean[t5] = (bn_sum[t5] * (1.0f / 32));;
}
for (t5=0;t5<=511;t5++) {
  running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * bn_mean[t5]));;
}
for (t5=0;t5<=511;t5++) {
  for (t7=31;t7<=62;t7++) {
    bn_sqsum[t5] += ((I[t7 - 31][0][0][t5] - bn_mean[t5]) * (I[t7 - 31][0][0][t5] - bn_mean[t5]));;
  }
}
for (t5=0;t5<=511;t5++) {
  bn_var[t5] = (bn_sqsum[t5] * (1.0f / 32));;
}
for (t5=0;t5<=511;t5++) {
  invstd[t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
}
for (t5=0;t5<=511;t5++) {
  Xnorm[0][0][0][t5] = ((I[0][0][0][t5] - bn_mean[t5]) * invstd[t5]);;
}
for (t5=0;t5<=511;t5++) {
  Y[0][0][0][t5] = ((bn_gamma[t5] * Xnorm[0][0][0][t5]) + bn_beta[t5]);;
}
for (t5=0;t5<=511;t5++) {
  running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 32) / (((float) 32) - 1.0f)))));;
}
for (t5=0;t5<=511;t5++) {
  for (t7=63;t7<=93;t7++) {
    Xnorm[t7 - 62][0][0][t5] = ((I[t7 - 62][0][0][t5] - bn_mean[t5]) * invstd[t5]);;
    Y[t7 - 62][0][0][t5] = ((bn_gamma[t5] * Xnorm[t7 - 62][0][0][t5]) + bn_beta[t5]);;
  }
}
}

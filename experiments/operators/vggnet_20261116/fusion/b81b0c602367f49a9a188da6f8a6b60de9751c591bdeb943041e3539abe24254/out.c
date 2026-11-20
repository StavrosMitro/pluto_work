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
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  bn_sqsum[t1] = 0.0f;;
  bn_sum[t1] = 0.0f;;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        bn_sum[t1] += I[t3][t1][t4][t5];;
      }
    }
  }
  bn_mean[t1] = (bn_sum[t1] * (1.0f / 32768));;
  running_mean[t1] = (((1.0f - 0.1f) * running_mean[t1]) + (0.1f * bn_mean[t1]));;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        bn_sqsum[t1] += ((I[t3][t1][t4][t5] - bn_mean[t1]) * (I[t3][t1][t4][t5] - bn_mean[t1]));;
      }
    }
  }
  bn_var[t1] = (bn_sqsum[t1] * (1.0f / 32768));;
  invstd[t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        Xnorm[t3][t1][t4][t5] = ((I[t3][t1][t4][t5] - bn_mean[t1]) * invstd[t1]);;
        Y[t3][t1][t4][t5] = ((bn_gamma[t1] * Xnorm[t3][t1][t4][t5]) + bn_beta[t1]);;
      }
    }
  }
  running_var[t1] = (((1.0f - 0.1f) * running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
}
}

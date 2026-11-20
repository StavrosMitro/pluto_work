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

  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=63;t1++) {
  bn_sum[t1] = 0.0f;;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=15;t4++) {
      for (t5=0;t5<=15;t5++) {
        bn_sum[t1] += I[t3][t1][t4][t5];;
      }
    }
  }
  bn_mean[t1] = (bn_sum[t1] * (1.0f / 8192));;
  bn_sqsum[t1] = 0.0f;;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=15;t4++) {
      for (t5=0;t5<=15;t5++) {
        bn_sqsum[t1] += ((I[t3][t1][t4][t5] - bn_mean[t1]) * (I[t3][t1][t4][t5] - bn_mean[t1]));;
      }
    }
  }
  bn_var[t1] = (bn_sqsum[t1] * (1.0f / 8192));;
  running_mean[t1] = (((1.0f - 0.1f) * running_mean[t1]) + (0.1f * bn_mean[t1]));;
  running_var[t1] = (((1.0f - 0.1f) * running_var[t1]) + (0.1f * (bn_var[t1] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  invstd[t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=15;t4++) {
      for (t5=0;t5<=15;t5++) {
        Xnorm[t3][t1][t4][t5] = ((I[t3][t1][t4][t5] - bn_mean[t1]) * invstd[t1]);;
        Y[t3][t1][t4][t5] = ((bn_gamma[t1] * Xnorm[t3][t1][t4][t5]) + bn_beta[t1]);;
      }
    }
  }
}
}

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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=7;t1++) {
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    bn_sum[t4] = 0.0f;;
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=31;t7++) {
        for (t8=0;t8<=31;t8++) {
          bn_sum[t4] += I[t6][t7][t8][t4];;
        }
      }
    }
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    bn_mean[t4] = (bn_sum[t4] * (1.0f / 32768));;
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    bn_sqsum[t4] = 0.0f;;
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=31;t7++) {
        for (t8=0;t8<=31;t8++) {
          bn_sqsum[t4] += ((I[t6][t7][t8][t4] - bn_mean[t4]) * (I[t6][t7][t8][t4] - bn_mean[t4]));;
        }
      }
    }
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    bn_var[t4] = (bn_sqsum[t4] * (1.0f / 32768));;
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    running_mean[t4] = (((1.0f - 0.1f) * running_mean[t4]) + (0.1f * bn_mean[t4]));;
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    running_var[t4] = (((1.0f - 0.1f) * running_var[t4]) + (0.1f * (bn_var[t4] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    invstd[t4] = (1.0f / sqrtf(bn_var[t4] + 0.00001));;
  }
  for (t4=4*t1;t4<=4*t1+3;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=31;t7++) {
        for (t8=0;t8<=31;t8++) {
          Xnorm[t6][t7][t8][t4] = ((I[t6][t7][t8][t4] - bn_mean[t4]) * invstd[t4]);;
          Y[t6][t7][t8][t4] = ((bn_gamma[t4] * Xnorm[t6][t7][t8][t4]) + bn_beta[t4]);;
        }
      }
    }
  }
}
}

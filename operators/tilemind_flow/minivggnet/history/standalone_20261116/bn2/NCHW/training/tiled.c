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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=7;t2++) {
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_sqsum[t5] = 0.0f;;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_sum[t5] = 0.0f;;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=0;t7<=31;t7++) {
      for (t9=0;t9<=31;t9++) {
        for (t11=0;t11<=31;t11++) {
          bn_sum[t5] += I[t7][t5][t9][t11];;
        }
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_mean[t5] = (bn_sum[t5] * (1.0f / 32768));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    running_mean[t5] = (((1.0f - 0.1f) * running_mean[t5]) + (0.1f * bn_mean[t5]));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=0;t7<=31;t7++) {
      for (t9=0;t9<=31;t9++) {
        for (t11=0;t11<=31;t11++) {
          bn_sqsum[t5] += ((I[t7][t5][t9][t11] - bn_mean[t5]) * (I[t7][t5][t9][t11] - bn_mean[t5]));;
        }
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    bn_var[t5] = (bn_sqsum[t5] * (1.0f / 32768));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    invstd[t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    for (t7=0;t7<=31;t7++) {
      for (t9=0;t9<=31;t9++) {
        for (t11=0;t11<=31;t11++) {
          Xnorm[t7][t5][t9][t11] = ((I[t7][t5][t9][t11] - bn_mean[t5]) * invstd[t5]);;
          Y[t7][t5][t9][t11] = ((bn_gamma[t5] * Xnorm[t7][t5][t9][t11]) + bn_beta[t5]);;
        }
      }
    }
  }
  for (t5=4*t2;t5<=4*t2+3;t5++) {
    running_var[t5] = (((1.0f - 0.1f) * running_var[t5]) + (0.1f * (bn_var[t5] * (((float) 32768) / (((float) 32768) - 1.0f)))));;
  }
}
}

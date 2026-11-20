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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    bn_sum[t4] = 0.0f;;
  }
  for (t3=0;t3<=1;t3++) {
    for (t4=32*t1;t4<=32*t1+31;t4++) {
      for (t6=16*t3;t6<=16*t3+15;t6++) {
        for (t7=0;t7<=15;t7++) {
          for (t8=0;t8<=15;t8++) {
            bn_sum[t4] += I[t6][t4][t7][t8];;
          }
        }
      }
    }
  }
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    bn_mean[t4] = (bn_sum[t4] * (1.0f / 8192));;
  }
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    bn_sqsum[t4] = 0.0f;;
  }
  for (t3=0;t3<=1;t3++) {
    for (t4=32*t1;t4<=32*t1+31;t4++) {
      for (t6=16*t3;t6<=16*t3+15;t6++) {
        for (t7=0;t7<=15;t7++) {
          for (t8=0;t8<=15;t8++) {
            bn_sqsum[t4] += ((I[t6][t4][t7][t8] - bn_mean[t4]) * (I[t6][t4][t7][t8] - bn_mean[t4]));;
          }
        }
      }
    }
  }
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    bn_var[t4] = (bn_sqsum[t4] * (1.0f / 8192));;
  }
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    running_mean[t4] = (((1.0f - 0.1f) * running_mean[t4]) + (0.1f * bn_mean[t4]));;
  }
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    running_var[t4] = (((1.0f - 0.1f) * running_var[t4]) + (0.1f * (bn_var[t4] * (((float) 8192) / (((float) 8192) - 1.0f)))));;
  }
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    invstd[t4] = (1.0f / sqrtf(bn_var[t4] + 0.00001));;
  }
  for (t3=0;t3<=1;t3++) {
    for (t4=32*t1;t4<=32*t1+31;t4++) {
      for (t6=16*t3;t6<=16*t3+15;t6++) {
        for (t7=0;t7<=15;t7++) {
          for (t8=0;t8<=15;t8++) {
            Xnorm[t6][t4][t7][t8] = ((I[t6][t4][t7][t8] - bn_mean[t4]) * invstd[t4]);;
            Y[t6][t4][t7][t8] = ((bn_gamma[t4] * Xnorm[t6][t4][t7][t8]) + bn_beta[t4]);;
          }
        }
      }
    }
  }
}
}

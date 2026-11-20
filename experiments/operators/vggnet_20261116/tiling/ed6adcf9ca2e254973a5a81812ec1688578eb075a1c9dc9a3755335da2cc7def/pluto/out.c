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
for (t1=0;t1<=3;t1++) {
  for (t4=8*t1;t4<=8*t1+7;t4++) {
    S1[t4] = 0.0f;;
  }
  for (t4=8*t1;t4<=8*t1+7;t4++) {
    S2[t4] = 0.0f;;
  }
  for (t4=8*t1;t4<=8*t1+7;t4++) {
    DG[t4] = 0.0f;;
  }
  for (t4=8*t1;t4<=8*t1+7;t4++) {
    DB[t4] = 0.0f;;
  }
  for (t3=0;t3<=3;t3++) {
    for (t4=8*t1;t4<=8*t1+7;t4++) {
      for (t6=8*t3;t6<=8*t3+7;t6++) {
        for (t7=0;t7<=31;t7++) {
          for (t8=0;t8<=31;t8++) {
            DG[t4] += (Xnorm[t6][t4][t7][t8] * DY[t6][t4][t7][t8]);;
            DB[t4] += DY[t6][t4][t7][t8];;
            DXnorm[t6][t4][t7][t8] = (DY[t6][t4][t7][t8] * bn_gamma[t4]);;
            S1[t4] += DXnorm[t6][t4][t7][t8];;
            S2[t4] += (DXnorm[t6][t4][t7][t8] * Xnorm[t6][t4][t7][t8]);;
          }
        }
      }
    }
  }
  for (t4=8*t1;t4<=8*t1+7;t4++) {
    invstd[t4] = (1.0f / sqrtf(bn_var[t4] + 0.00001));;
  }
  for (t3=0;t3<=3;t3++) {
    for (t4=8*t1;t4<=8*t1+7;t4++) {
      for (t6=8*t3;t6<=8*t3+7;t6++) {
        for (t7=0;t7<=31;t7++) {
          for (t8=0;t8<=31;t8++) {
            DX[t6][t4][t7][t8] = (invstd[t4] * (DXnorm[t6][t4][t7][t8] - ((S1[t4] + (Xnorm[t6][t4][t7][t8] * S2[t4])) / ((float) 32768))));;
          }
        }
      }
    }
  }
}
}

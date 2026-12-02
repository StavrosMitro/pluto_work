#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][16][16][64];
float Y[32][16][16][64];
float Xnorm[32][16][16][64];
float DY[32][16][16][64];
float DX[32][16][16][64];
float DXnorm[32][16][16][64];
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
for (t1=0;t1<=7;t1++) {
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
  for (t4=8*t1;t4<=8*t1+7;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=15;t7++) {
        for (t8=0;t8<=15;t8++) {
          DG[t4] += (Xnorm[t6][t7][t8][t4] * DY[t6][t7][t8][t4]);;
          DB[t4] += DY[t6][t7][t8][t4];;
          DXnorm[t6][t7][t8][t4] = (DY[t6][t7][t8][t4] * bn_gamma[t4]);;
          S1[t4] += DXnorm[t6][t7][t8][t4];;
          S2[t4] += (DXnorm[t6][t7][t8][t4] * Xnorm[t6][t7][t8][t4]);;
        }
      }
    }
  }
  for (t4=8*t1;t4<=8*t1+7;t4++) {
    invstd[t4] = (1.0f / sqrtf(bn_var[t4] + 0.00001));;
  }
  for (t4=8*t1;t4<=8*t1+7;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=0;t7<=15;t7++) {
        for (t8=0;t8<=15;t8++) {
          DX[t6][t7][t8][t4] = (invstd[t4] * (DXnorm[t6][t7][t8][t4] - ((S1[t4] + (Xnorm[t6][t7][t8][t4] * S2[t4])) / ((float) 8192))));;
        }
      }
    }
  }
}
}

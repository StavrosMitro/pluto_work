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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=3;t1++) {
  for (t6=8*t1;t6<=8*t1+7;t6++) {
    invstd[t6] = (1.0f / sqrtf(running_var[t6] + 0.00001));;
  }
  for (t4=0;t4<=1;t4++) {
    for (t6=8*t1;t6<=8*t1+7;t6++) {
      for (t8=0;t8<=31;t8++) {
        for (t9=16*t4;t9<=16*t4+15;t9++) {
          for (t10=0;t10<=31;t10++) {
            Y[t8][t9][t10][t6] = (((bn_gamma[t6] * (I[t8][t9][t10][t6] - running_mean[t6])) * invstd[t6]) + bn_beta[t6]);;
          }
        }
      }
    }
  }
}
}

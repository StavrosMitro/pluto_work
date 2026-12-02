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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t6=32*t1;t6<=32*t1+31;t6++) {
    invstd[t6] = (1.0f / sqrtf(running_var[t6] + 0.00001));;
  }
  for (t3=0;t3<=1;t3++) {
    for (t6=32*t1;t6<=32*t1+31;t6++) {
      for (t8=16*t3;t8<=16*t3+15;t8++) {
        for (t9=0;t9<=15;t9++) {
          for (t10=0;t10<=15;t10++) {
            Y[t8][t9][t10][t6] = (((bn_gamma[t6] * (I[t8][t9][t10][t6] - running_mean[t6])) * invstd[t6]) + bn_beta[t6]);;
          }
        }
      }
    }
  }
}
}

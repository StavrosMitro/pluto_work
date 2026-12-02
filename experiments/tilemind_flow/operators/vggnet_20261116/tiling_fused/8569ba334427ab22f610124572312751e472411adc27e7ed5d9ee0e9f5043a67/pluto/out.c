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
  int s1, s2, s3, s4, s5;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t9=32*t2;t9<=32*t2+31;t9++) {
    invstd[t9] = (1.0f / sqrtf(running_var[t9] + 0.00001));;
  }
  for (t6=0;t6<=1;t6++) {
    for (t9=32*t2;t9<=32*t2+31;t9++) {
      for (t11=0;t11<=15;t11++) {
        for (t13=8*t6;t13<=8*t6+7;t13++) {
          for (t15=0;t15<=31;t15++) {
            Y[t15][t11][t13][t9] = (((bn_gamma[t9] * (I[t15][t11][t13][t9] - running_mean[t9])) * invstd[t9]) + bn_beta[t9]);;
          }
        }
      }
    }
  }
}
}

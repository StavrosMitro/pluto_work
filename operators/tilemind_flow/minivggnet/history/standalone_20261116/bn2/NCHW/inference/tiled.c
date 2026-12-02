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
  int s1, s2, s3, s4, s5;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t9=8*t2;t9<=8*t2+7;t9++) {
    invstd[t9] = (1.0f / sqrtf(running_var[t9] + 0.00001));;
  }
  for (t6=0;t6<=1;t6++) {
    for (t9=8*t2;t9<=8*t2+7;t9++) {
      for (t11=0;t11<=31;t11++) {
        for (t13=16*t6;t13<=16*t6+15;t13++) {
          for (t15=0;t15<=31;t15++) {
            Y[t11][t9][t13][t15] = (((bn_gamma[t9] * (I[t11][t9][t13][t15] - running_mean[t9])) * invstd[t9]) + bn_beta[t9]);;
          }
        }
      }
    }
  }
}
}

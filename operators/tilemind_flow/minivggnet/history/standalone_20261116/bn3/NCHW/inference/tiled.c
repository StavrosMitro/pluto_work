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
  int s1, s2, s3, s4, s5;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
 register int lbv, ubv;
for (t9=0;t9<=63;t9++) {
  invstd[t9] = (1.0f / sqrtf(running_var[t9] + 0.00001));;
}
for (t4=0;t4<=3;t4++) {
  for (t9=0;t9<=63;t9++) {
    for (t11=4*t4;t11<=4*t4+3;t11++) {
      for (t13=0;t13<=31;t13++) {
        for (t15=0;t15<=15;t15++) {
          Y[t13][t9][t11][t15] = (((bn_gamma[t9] * (I[t13][t9][t11][t15] - running_mean[t9])) * invstd[t9]) + bn_beta[t9]);;
        }
      }
    }
  }
}
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][64][288];
float R[32][64][288];
float bn_mean[64];
float bn_var[64];
float bn_gamma[64];
float bn_beta[64];
float bn_running_mean[64];
float bn_running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float bn_invstd[32][64];
float Xnorm[32][64][16][16];
float Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void)
{
  int s1;
  int s2;
  int s3;
  int s4;
  int s5;
  int s6;
  int s7;
  register int l0;
  register int u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t9=8*t2;t9<=8*t2+7;t9++) {
    for (t11=0;t11<=63;t11++) {
      for (t13=0;t13<=287;t13++) {
        O[t9][t11][t13] = bias[t11];;
      }
    }
  }
  for (t9=8*t2;t9<=8*t2+7;t9++) {
    for (t11=0;t11<=63;t11++) {
      for (t13=0;t13<=63;t13++) {
        for (t15=2*t13;t15<=2*t13+2;t15++) {
          for (t17=0;t17<=2;t17++) {
            for (t19=0;t19<=287;t19++) {
              O[t9][t11][t19] += (I[t9][t13][-36 * t13 + 18 * t15 + t17 + t19] * W[t11][t13][-2 * t13 + t15][t17]);;
            }
          }
        }
      }
    }
  }
  for (t9=8*t2;t9<=8*t2+7;t9++) {
    for (t11=0;t11<=63;t11++) {
      for (t13=0;t13<=287;t13++) {
        R[t9][t11][t13] = ((O[t9][t11][t13] > 0.0f) ? O[t9][t11][t13] : 0.0f);;
      }
    }
  }
}
}

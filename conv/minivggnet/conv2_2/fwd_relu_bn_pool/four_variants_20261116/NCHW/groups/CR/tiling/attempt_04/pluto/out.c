#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];
float R[32][64][16][16];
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
  int s8;
  register int l0;
  register int u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24, t25, t26, t27, t28;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t15=8*t2;t15<=8*t2+7;t15++) {
    for (t17=0;t17<=63;t17++) {
      for (t19=0;t19<=15;t19++) {
        for (t21=0;t21<=15;t21++) {
          O[t15][t17][t19][t21] = bias[t17];;
        }
      }
    }
  }
  for (t15=8*t2;t15<=8*t2+7;t15++) {
    for (t17=0;t17<=63;t17++) {
      for (t19=0;t19<=15;t19++) {
        for (t21=0;t21<=63;t21++) {
          for (t23=2*t21;t23<=2*t21+2;t23++) {
            for (t25=2*t21+2*t23;t25<=2*t21+2*t23+2;t25++) {
              for (t27=0;t27<=15;t27++) {
                O[t15][t17][t19][t27] += (I[t15][t21][t19 - 2 * t21 + t23][-2 * t21 - 2 * t23 + t25 + t27] * W[t17][t21][-2 * t21 + t23][-2 * t21 - 2 * t23 + t25]);;
              }
            }
          }
        }
      }
    }
  }
  for (t15=8*t2;t15<=8*t2+7;t15++) {
    for (t17=0;t17<=63;t17++) {
      for (t19=0;t19<=15;t19++) {
        for (t21=0;t21<=15;t21++) {
          R[t15][t17][t19][t21] = ((O[t15][t17][t19][t21] > 0.0f) ? O[t15][t17][t19][t21] : 0.0f);;
        }
      }
    }
  }
}
}

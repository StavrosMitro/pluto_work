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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t4=0;t4<=63;t4++) {
    for (t6=0;t6<=15;t6++) {
      for (t8=0;t8<=15;t8++) {
        O[t2][t4][t6][t8] = bias[t4];;
      }
      for (t8=0;t8<=63;t8++) {
        for (t10=2*t8;t10<=2*t8+2;t10++) {
          for (t12=2*t8+2*t10;t12<=2*t8+2*t10+2;t12++) {
            for (t14=0;t14<=15;t14++) {
              O[t2][t4][t6][t14] += (I[t2][t8][t6 - 2 * t8 + t10][-2 * t8 - 2 * t10 + t12 + t14] * W[t4][t8][-2 * t8 + t10][-2 * t8 - 2 * t10 + t12]);;
            }
          }
        }
      }
      for (t8=0;t8<=15;t8++) {
        R[t2][t4][t6][t8] = ((O[t2][t4][t6][t8] > 0.0f) ? O[t2][t4][t6][t8] : 0.0f);;
      }
    }
  }
}
}

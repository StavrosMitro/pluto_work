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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t4=0;t4<=63;t4++) {
    for (t6=0;t6<=287;t6++) {
      O[t2][t4][t6] = bias[t4];;
    }
    for (t6=0;t6<=63;t6++) {
      for (t8=2*t6;t8<=2*t6+2;t8++) {
        for (t10=0;t10<=2;t10++) {
          for (t12=0;t12<=287;t12++) {
            O[t2][t4][t12] += (I[t2][t6][-36 * t6 + 18 * t8 + t10 + t12] * W[t4][t6][-2 * t6 + t8][t10]);;
          }
        }
      }
    }
    for (t6=0;t6<=287;t6++) {
      R[t2][t4][t6] = ((O[t2][t4][t6] > 0.0f) ? O[t2][t4][t6] : 0.0f);;
    }
  }
}
}


#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))


float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void) {
  int s1, s2, s3, s4;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t4=0;t4<=63;t4++) {
    for (t6=0;t6<=7;t6++) {
      for (t8=0;t8<=7;t8++) {
        P[t2][t4][t6][t8] = ((((Y[t2][t4][2 * t6][2 * t8] >= Y[t2][t4][2 * t6 + 1][2 * t8]) ? Y[t2][t4][2 * t6][2 * t8] : Y[t2][t4][2 * t6 + 1][2 * t8]) >= ((Y[t2][t4][2 * t6][2 * t8 + 1] >= Y[t2][t4][2 * t6 + 1][2 * t8 + 1]) ? Y[t2][t4][2 * t6][2 * t8 + 1] : Y[t2][t4][2 * t6 + 1][2 * t8 + 1])) ? ((Y[t2][t4][2 * t6][2 * t8] >= Y[t2][t4][2 * t6 + 1][2 * t8]) ? Y[t2][t4][2 * t6][2 * t8] : Y[t2][t4][2 * t6 + 1][2 * t8]) : ((Y[t2][t4][2 * t6][2 * t8 + 1] >= Y[t2][t4][2 * t6 + 1][2 * t8 + 1]) ? Y[t2][t4][2 * t6][2 * t8 + 1] : Y[t2][t4][2 * t6 + 1][2 * t8 + 1]));;
        PoolIdx[t2][t4][t6][t8] = ((((Y[t2][t4][2 * t6][2 * t8] >= Y[t2][t4][2 * t6 + 1][2 * t8]) && (Y[t2][t4][2 * t6][2 * t8] >= Y[t2][t4][2 * t6][2 * t8 + 1])) && (Y[t2][t4][2 * t6][2 * t8] >= Y[t2][t4][2 * t6 + 1][2 * t8 + 1])) ? 0 : (((Y[t2][t4][2 * t6 + 1][2 * t8] >= Y[t2][t4][2 * t6][2 * t8 + 1]) && (Y[t2][t4][2 * t6 + 1][2 * t8] >= Y[t2][t4][2 * t6 + 1][2 * t8 + 1])) ? 2 : ((Y[t2][t4][2 * t6][2 * t8 + 1] >= Y[t2][t4][2 * t6 + 1][2 * t8 + 1]) ? 1 : 3)));;
      }
    }
  }
}
}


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
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=63;t2++) {
    for (t3=0;t3<=7;t3++) {
      lbv=0;
      ubv=7;
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        P[t1][t2][t3][t4] = ((((Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4]) ? Y[t1][t2][2 * t3][2 * t4] : Y[t1][t2][2 * t3 + 1][2 * t4]) >= ((Y[t1][t2][2 * t3][2 * t4 + 1] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1]) ? Y[t1][t2][2 * t3][2 * t4 + 1] : Y[t1][t2][2 * t3 + 1][2 * t4 + 1])) ? ((Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4]) ? Y[t1][t2][2 * t3][2 * t4] : Y[t1][t2][2 * t3 + 1][2 * t4]) : ((Y[t1][t2][2 * t3][2 * t4 + 1] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1]) ? Y[t1][t2][2 * t3][2 * t4 + 1] : Y[t1][t2][2 * t3 + 1][2 * t4 + 1]));;
        PoolIdx[t1][t2][t3][t4] = ((((Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4]) && (Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3][2 * t4 + 1])) && (Y[t1][t2][2 * t3][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1])) ? 0 : (((Y[t1][t2][2 * t3 + 1][2 * t4] >= Y[t1][t2][2 * t3][2 * t4 + 1]) && (Y[t1][t2][2 * t3 + 1][2 * t4] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1])) ? 2 : ((Y[t1][t2][2 * t3][2 * t4 + 1] >= Y[t1][t2][2 * t3 + 1][2 * t4 + 1]) ? 1 : 3)));;
      }
    }
  }
}
}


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
#pragma scop



for (s1=0;s1<=31;s1++) {
  for (s2=0;s2<=63;s2++) {
    for (s3=0;s3<=7;s3++) {
      l0=0;
      u0=7;


      for (s4=l0;s4<=u0;s4++) {
        P[s1][s2][s3][s4] = ((((Y[s1][s2][2 * s3][2 * s4] >= Y[s1][s2][2 * s3 + 1][2 * s4]) ? Y[s1][s2][2 * s3][2 * s4] : Y[s1][s2][2 * s3 + 1][2 * s4]) >= ((Y[s1][s2][2 * s3][2 * s4 + 1] >= Y[s1][s2][2 * s3 + 1][2 * s4 + 1]) ? Y[s1][s2][2 * s3][2 * s4 + 1] : Y[s1][s2][2 * s3 + 1][2 * s4 + 1])) ? ((Y[s1][s2][2 * s3][2 * s4] >= Y[s1][s2][2 * s3 + 1][2 * s4]) ? Y[s1][s2][2 * s3][2 * s4] : Y[s1][s2][2 * s3 + 1][2 * s4]) : ((Y[s1][s2][2 * s3][2 * s4 + 1] >= Y[s1][s2][2 * s3 + 1][2 * s4 + 1]) ? Y[s1][s2][2 * s3][2 * s4 + 1] : Y[s1][s2][2 * s3 + 1][2 * s4 + 1]));;
        PoolIdx[s1][s2][s3][s4] = ((((Y[s1][s2][2 * s3][2 * s4] >= Y[s1][s2][2 * s3 + 1][2 * s4]) && (Y[s1][s2][2 * s3][2 * s4] >= Y[s1][s2][2 * s3][2 * s4 + 1])) && (Y[s1][s2][2 * s3][2 * s4] >= Y[s1][s2][2 * s3 + 1][2 * s4 + 1])) ? 0 : (((Y[s1][s2][2 * s3 + 1][2 * s4] >= Y[s1][s2][2 * s3][2 * s4 + 1]) && (Y[s1][s2][2 * s3 + 1][2 * s4] >= Y[s1][s2][2 * s3 + 1][2 * s4 + 1])) ? 2 : ((Y[s1][s2][2 * s3][2 * s4 + 1] >= Y[s1][s2][2 * s3 + 1][2 * s4 + 1]) ? 1 : 3)));;
      }
    }
  }
}

#pragma endscop
}

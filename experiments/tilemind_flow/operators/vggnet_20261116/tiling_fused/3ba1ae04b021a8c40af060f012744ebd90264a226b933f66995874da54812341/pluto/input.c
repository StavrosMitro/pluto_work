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
#pragma scop



for (s1=0;s1<=63;s1++) {
  invstd[s1] = (1.0f / sqrtf(running_var[s1] + 0.00001));;
  for (s2=0;s2<=15;s2++) {
    for (s3=0;s3<=31;s3++) {
      l0=0;
      u0=15;
      for (s4=l0;s4<=u0;s4++) {
        Y[s3][s1][s2][s4] = (((bn_gamma[s1] * (I[s3][s1][s2][s4] - running_mean[s1])) * invstd[s1]) + bn_beta[s1]);;
      }
    }
  }
}

#pragma endscop
}

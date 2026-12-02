#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][1][1][512];
float Y[32][1][1][512];
float Xnorm[32][1][1][512];
float DY[32][1][1][512];
float DX[32][1][1][512];
float DXnorm[32][1][1][512];
float bn_gamma[512];
float bn_beta[512];
float bn_mean[512];
float bn_var[512];
float running_mean[512];
float running_var[512];
float bn_sum[512];
float bn_sqsum[512];
float invstd[512];
float DG[512];
float DB[512];
float S1[512];
float S2[512];
void kernel(void){
  int s1, s2, s3;
 register int l0, u0;
#pragma scop



for (s1=0;s1<=511;s1++) {
  invstd[s1] = (1.0f / sqrtf(running_var[s1] + 0.00001));;
  l0=0;
  u0=31;
  for (s2=l0;s2<=u0;s2++) {
    Y[s2][0][0][s1] = (((bn_gamma[s1] * (I[s2][0][0][s1] - running_mean[s1])) * invstd[s1]) + bn_beta[s1]);;
  }
}

#pragma endscop
}

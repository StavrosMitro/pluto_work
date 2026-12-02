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
  int s1, s2, s3, s4;
 register int l0, u0;
#pragma scop



for (s1=0;s1<=511;s1++) {
  DXnorm[0][0][0][s1] = (DY[0][0][0][s1] * bn_gamma[s1]);;
  DB[s1] = 0.0f;;
  DB[s1] += DY[0][0][0][s1];;
  DG[s1] = 0.0f;;
  DG[s1] += (Xnorm[0][0][0][s1] * DY[0][0][0][s1]);;
  S2[s1] = 0.0f;;
  S2[s1] += (DXnorm[0][0][0][s1] * Xnorm[0][0][0][s1]);;
  S1[s1] = 0.0f;;
  S1[s1] += DXnorm[0][0][0][s1];;
  for (s2=1;s2<=30;s2++) {
    DXnorm[s2][0][0][s1] = (DY[s2][0][0][s1] * bn_gamma[s1]);;
    DB[s1] += DY[s2][0][0][s1];;
    DG[s1] += (Xnorm[s2][0][0][s1] * DY[s2][0][0][s1]);;
    S2[s1] += (DXnorm[s2][0][0][s1] * Xnorm[s2][0][0][s1]);;
    S1[s1] += DXnorm[s2][0][0][s1];;
  }
  invstd[s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
  DXnorm[31][0][0][s1] = (DY[31][0][0][s1] * bn_gamma[s1]);;
  DB[s1] += DY[31][0][0][s1];;
  DG[s1] += (Xnorm[31][0][0][s1] * DY[31][0][0][s1]);;
  S2[s1] += (DXnorm[31][0][0][s1] * Xnorm[31][0][0][s1]);;
  S1[s1] += DXnorm[31][0][0][s1];;
  for (s2=31;s2<=62;s2++) {
    DX[(s2-31)][0][0][s1] = (invstd[s1] * (DXnorm[(s2-31)][0][0][s1] - ((S1[s1] + (Xnorm[(s2-31)][0][0][s1] * S2[s1])) / ((float) 32))));;
  }
}

#pragma endscop
}

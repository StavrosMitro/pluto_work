#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][16][16][64];
float Y[32][16][16][64];
float Xnorm[32][16][16][64];
float DY[32][16][16][64];
float DX[32][16][16][64];
float DXnorm[32][16][16][64];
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
  int s1, s2, s3, s4, s5, s6;
 register int l0, u0;
#pragma scop



for (s1=0;s1<=63;s1++) {
  DXnorm[0][0][0][s1] = (DY[0][0][0][s1] * bn_gamma[s1]);;
  DB[s1] = 0.0f;;
  DB[s1] += DY[0][0][0][s1];;
  DG[s1] = 0.0f;;
  DG[s1] += (Xnorm[0][0][0][s1] * DY[0][0][0][s1]);;
  S2[s1] = 0.0f;;
  S2[s1] += (DXnorm[0][0][0][s1] * Xnorm[0][0][0][s1]);;
  S1[s1] = 0.0f;;
  S1[s1] += DXnorm[0][0][0][s1];;
  for (s4=1;s4<=15;s4++) {
    DXnorm[0][0][s4][s1] = (DY[0][0][s4][s1] * bn_gamma[s1]);;
    DB[s1] += DY[0][0][s4][s1];;
    DG[s1] += (Xnorm[0][0][s4][s1] * DY[0][0][s4][s1]);;
    S2[s1] += (DXnorm[0][0][s4][s1] * Xnorm[0][0][s4][s1]);;
    S1[s1] += DXnorm[0][0][s4][s1];;
  }
  for (s3=1;s3<=15;s3++) {
    for (s4=0;s4<=15;s4++) {
      DXnorm[0][s3][s4][s1] = (DY[0][s3][s4][s1] * bn_gamma[s1]);;
      DB[s1] += DY[0][s3][s4][s1];;
      DG[s1] += (Xnorm[0][s3][s4][s1] * DY[0][s3][s4][s1]);;
      S2[s1] += (DXnorm[0][s3][s4][s1] * Xnorm[0][s3][s4][s1]);;
      S1[s1] += DXnorm[0][s3][s4][s1];;
    }
  }
  for (s2=1;s2<=30;s2++) {
    for (s3=0;s3<=15;s3++) {
      for (s4=0;s4<=15;s4++) {
        DXnorm[s2][s3][s4][s1] = (DY[s2][s3][s4][s1] * bn_gamma[s1]);;
        DB[s1] += DY[s2][s3][s4][s1];;
        DG[s1] += (Xnorm[s2][s3][s4][s1] * DY[s2][s3][s4][s1]);;
        S2[s1] += (DXnorm[s2][s3][s4][s1] * Xnorm[s2][s3][s4][s1]);;
        S1[s1] += DXnorm[s2][s3][s4][s1];;
      }
    }
  }
  for (s3=0;s3<=14;s3++) {
    for (s4=0;s4<=15;s4++) {
      DXnorm[31][s3][s4][s1] = (DY[31][s3][s4][s1] * bn_gamma[s1]);;
      DB[s1] += DY[31][s3][s4][s1];;
      DG[s1] += (Xnorm[31][s3][s4][s1] * DY[31][s3][s4][s1]);;
      S2[s1] += (DXnorm[31][s3][s4][s1] * Xnorm[31][s3][s4][s1]);;
      S1[s1] += DXnorm[31][s3][s4][s1];;
    }
  }
  for (s4=0;s4<=14;s4++) {
    DXnorm[31][15][s4][s1] = (DY[31][15][s4][s1] * bn_gamma[s1]);;
    DB[s1] += DY[31][15][s4][s1];;
    DG[s1] += (Xnorm[31][15][s4][s1] * DY[31][15][s4][s1]);;
    S2[s1] += (DXnorm[31][15][s4][s1] * Xnorm[31][15][s4][s1]);;
    S1[s1] += DXnorm[31][15][s4][s1];;
  }
  invstd[s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
  DXnorm[31][15][15][s1] = (DY[31][15][15][s1] * bn_gamma[s1]);;
  DB[s1] += DY[31][15][15][s1];;
  DG[s1] += (Xnorm[31][15][15][s1] * DY[31][15][15][s1]);;
  S2[s1] += (DXnorm[31][15][15][s1] * Xnorm[31][15][15][s1]);;
  S1[s1] += DXnorm[31][15][15][s1];;
  for (s2=31;s2<=62;s2++) {
    for (s3=15;s3<=30;s3++) {
      for (s4=15;s4<=30;s4++) {
        DX[(s2-31)][(s3-15)][(s4-15)][s1] = (invstd[s1] * (DXnorm[(s2-31)][(s3-15)][(s4-15)][s1] - ((S1[s1] + (Xnorm[(s2-31)][(s3-15)][(s4-15)][s1] * S2[s1])) / ((float) 8192))));;
      }
    }
  }
}

#pragma endscop
}

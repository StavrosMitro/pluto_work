#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][32][32][32];
float Y[32][32][32][32];
float Xnorm[32][32][32][32];
float DY[32][32][32][32];
float DX[32][32][32][32];
float DXnorm[32][32][32][32];
float bn_gamma[32];
float bn_beta[32];
float bn_mean[32];
float bn_var[32];
float running_mean[32];
float running_var[32];
float bn_sum[32];
float bn_sqsum[32];
float invstd[32];
float DG[32];
float DB[32];
float S1[32];
float S2[32];
void kernel(void){
  int s1, s2, s3, s4, s5, s6;
 register int l0, u0;
#pragma scop



for (s1=0;s1<=31;s1++) {
  invstd[s1] = (1.0f / sqrtf(bn_var[s1] + 0.00001));;
  for (s4=0;s4<=31;s4++) {
    for (s5=0;s5<=31;s5++) {
      l0=0;
      u0=31;
      for (s6=l0;s6<=u0;s6++) {
        DXnorm[s4][s1][s5][s6] = (DY[s4][s1][s5][s6] * bn_gamma[s1]);;
      }
    }
  }
  DB[s1] = 0.0f;;
  for (s4=0;s4<=31;s4++) {
    for (s5=0;s5<=31;s5++) {
      for (s6=0;s6<=31;s6++) {
        DB[s1] += DY[s4][s1][s5][s6];;
      }
    }
  }
  DG[s1] = 0.0f;;
  for (s4=0;s4<=31;s4++) {
    for (s5=0;s5<=31;s5++) {
      for (s6=0;s6<=31;s6++) {
        DG[s1] += (Xnorm[s4][s1][s5][s6] * DY[s4][s1][s5][s6]);;
      }
    }
  }
  S2[s1] = 0.0f;;
  for (s4=0;s4<=31;s4++) {
    for (s5=0;s5<=31;s5++) {
      for (s6=0;s6<=31;s6++) {
        S2[s1] += (DXnorm[s4][s1][s5][s6] * Xnorm[s4][s1][s5][s6]);;
      }
    }
  }
  S1[s1] = 0.0f;;
  for (s4=0;s4<=31;s4++) {
    for (s5=0;s5<=31;s5++) {
      for (s6=0;s6<=31;s6++) {
        S1[s1] += DXnorm[s4][s1][s5][s6];;
      }
    }
  }
  for (s4=0;s4<=31;s4++) {
    for (s5=0;s5<=31;s5++) {
      l0=0;
      u0=31;
      for (s6=l0;s6<=u0;s6++) {
        DX[s4][s1][s5][s6] = (invstd[s1] * (DXnorm[s4][s1][s5][s6] - ((S1[s1] + (Xnorm[s4][s1][s5][s6] * S2[s1])) / ((float) 32768))));;
      }
    }
  }
}

#pragma endscop
}

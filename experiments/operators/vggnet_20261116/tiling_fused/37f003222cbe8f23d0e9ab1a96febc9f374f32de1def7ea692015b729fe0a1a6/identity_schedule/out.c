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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  invstd[t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        DXnorm[t4][t6][t8][t2] = (DY[t4][t6][t8][t2] * bn_gamma[t2]);;
      }
    }
  }
  DB[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        DB[t2] += DY[t4][t6][t8][t2];;
      }
    }
  }
  DG[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        DG[t2] += (Xnorm[t4][t6][t8][t2] * DY[t4][t6][t8][t2]);;
      }
    }
  }
  S2[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        S2[t2] += (DXnorm[t4][t6][t8][t2] * Xnorm[t4][t6][t8][t2]);;
      }
    }
  }
  S1[t2] = 0.0f;;
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        S1[t2] += DXnorm[t4][t6][t8][t2];;
      }
    }
  }
  for (t4=0;t4<=31;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=31;t8++) {
        DX[t4][t6][t8][t2] = (invstd[t2] * (DXnorm[t4][t6][t8][t2] - ((S1[t2] + (Xnorm[t4][t6][t8][t2] * S2[t2])) / ((float) 32768))));;
      }
    }
  }
}
}

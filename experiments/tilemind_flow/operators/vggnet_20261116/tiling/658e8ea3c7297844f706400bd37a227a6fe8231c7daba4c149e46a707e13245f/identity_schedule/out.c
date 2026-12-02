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

  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=511;t1++) {
  S1[t1] = 0.0f;;
  S2[t1] = 0.0f;;
  DG[t1] = 0.0f;;
  DB[t1] = 0.0f;;
  for (t3=0;t3<=31;t3++) {
    DG[t1] += (Xnorm[t3][0][0][t1] * DY[t3][0][0][t1]);;
    DB[t1] += DY[t3][0][0][t1];;
    DXnorm[t3][0][0][t1] = (DY[t3][0][0][t1] * bn_gamma[t1]);;
    S1[t1] += DXnorm[t3][0][0][t1];;
    S2[t1] += (DXnorm[t3][0][0][t1] * Xnorm[t3][0][0][t1]);;
  }
  invstd[t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  for (t3=0;t3<=31;t3++) {
    DX[t3][0][0][t1] = (invstd[t1] * (DXnorm[t3][0][0][t1] - ((S1[t1] + (Xnorm[t3][0][0][t1] * S2[t1])) / ((float) 32))));;
  }
}
}

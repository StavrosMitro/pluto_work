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
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=511;t2++) {
  DXnorm[0][0][0][t2] = (DY[0][0][0][t2] * bn_gamma[t2]);;
  DB[t2] = 0.0f;;
  DB[t2] += DY[0][0][0][t2];;
  DG[t2] = 0.0f;;
  DG[t2] += (Xnorm[0][0][0][t2] * DY[0][0][0][t2]);;
  S2[t2] = 0.0f;;
  S2[t2] += (DXnorm[0][0][0][t2] * Xnorm[0][0][0][t2]);;
  S1[t2] = 0.0f;;
  S1[t2] += DXnorm[0][0][0][t2];;
  for (t4=1;t4<=30;t4++) {
    DXnorm[t4][0][0][t2] = (DY[t4][0][0][t2] * bn_gamma[t2]);;
    DB[t2] += DY[t4][0][0][t2];;
    DG[t2] += (Xnorm[t4][0][0][t2] * DY[t4][0][0][t2]);;
    S2[t2] += (DXnorm[t4][0][0][t2] * Xnorm[t4][0][0][t2]);;
    S1[t2] += DXnorm[t4][0][0][t2];;
  }
  invstd[t2] = (1.0f / sqrtf(bn_var[t2] + 0.00001));;
  DXnorm[31][0][0][t2] = (DY[31][0][0][t2] * bn_gamma[t2]);;
  DB[t2] += DY[31][0][0][t2];;
  DG[t2] += (Xnorm[31][0][0][t2] * DY[31][0][0][t2]);;
  S2[t2] += (DXnorm[31][0][0][t2] * Xnorm[31][0][0][t2]);;
  S1[t2] += DXnorm[31][0][0][t2];;
  for (t4=31;t4<=62;t4++) {
    DX[t4 - 31][0][0][t2] = (invstd[t2] * (DXnorm[t4 - 31][0][0][t2] - ((S1[t2] + (Xnorm[t4 - 31][0][0][t2] * S2[t2])) / ((float) 32))));;
  }
}
}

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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=7;t2++) {
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DXnorm[0][0][0][t5] = (DY[0][0][0][t5] * bn_gamma[t5]);;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DB[t5] = 0.0f;;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DB[t5] += DY[0][0][0][t5];;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DG[t5] = 0.0f;;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DG[t5] += (Xnorm[0][0][0][t5] * DY[0][0][0][t5]);;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    S2[t5] = 0.0f;;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    S2[t5] += (DXnorm[0][0][0][t5] * Xnorm[0][0][0][t5]);;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    S1[t5] = 0.0f;;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    S1[t5] += DXnorm[0][0][0][t5];;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=1;t7<=15;t7++) {
      DXnorm[0][0][t7][t5] = (DY[0][0][t7][t5] * bn_gamma[t5]);;
      DB[t5] += DY[0][0][t7][t5];;
      DG[t5] += (Xnorm[0][0][t7][t5] * DY[0][0][t7][t5]);;
      S2[t5] += (DXnorm[0][0][t7][t5] * Xnorm[0][0][t7][t5]);;
      S1[t5] += DXnorm[0][0][t7][t5];;
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=1;t7<=15;t7++) {
      for (t9=0;t9<=15;t9++) {
        DXnorm[0][t7][t9][t5] = (DY[0][t7][t9][t5] * bn_gamma[t5]);;
        DB[t5] += DY[0][t7][t9][t5];;
        DG[t5] += (Xnorm[0][t7][t9][t5] * DY[0][t7][t9][t5]);;
        S2[t5] += (DXnorm[0][t7][t9][t5] * Xnorm[0][t7][t9][t5]);;
        S1[t5] += DXnorm[0][t7][t9][t5];;
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=1;t7<=30;t7++) {
      for (t9=0;t9<=15;t9++) {
        for (t11=0;t11<=15;t11++) {
          DXnorm[t7][t9][t11][t5] = (DY[t7][t9][t11][t5] * bn_gamma[t5]);;
          DB[t5] += DY[t7][t9][t11][t5];;
          DG[t5] += (Xnorm[t7][t9][t11][t5] * DY[t7][t9][t11][t5]);;
          S2[t5] += (DXnorm[t7][t9][t11][t5] * Xnorm[t7][t9][t11][t5]);;
          S1[t5] += DXnorm[t7][t9][t11][t5];;
        }
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=0;t7<=14;t7++) {
      for (t9=0;t9<=15;t9++) {
        DXnorm[31][t7][t9][t5] = (DY[31][t7][t9][t5] * bn_gamma[t5]);;
        DB[t5] += DY[31][t7][t9][t5];;
        DG[t5] += (Xnorm[31][t7][t9][t5] * DY[31][t7][t9][t5]);;
        S2[t5] += (DXnorm[31][t7][t9][t5] * Xnorm[31][t7][t9][t5]);;
        S1[t5] += DXnorm[31][t7][t9][t5];;
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=0;t7<=14;t7++) {
      DXnorm[31][15][t7][t5] = (DY[31][15][t7][t5] * bn_gamma[t5]);;
      DB[t5] += DY[31][15][t7][t5];;
      DG[t5] += (Xnorm[31][15][t7][t5] * DY[31][15][t7][t5]);;
      S2[t5] += (DXnorm[31][15][t7][t5] * Xnorm[31][15][t7][t5]);;
      S1[t5] += DXnorm[31][15][t7][t5];;
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    invstd[t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DXnorm[31][15][15][t5] = (DY[31][15][15][t5] * bn_gamma[t5]);;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DB[t5] += DY[31][15][15][t5];;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DG[t5] += (Xnorm[31][15][15][t5] * DY[31][15][15][t5]);;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    S2[t5] += (DXnorm[31][15][15][t5] * Xnorm[31][15][15][t5]);;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    S1[t5] += DXnorm[31][15][15][t5];;
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    for (t7=31;t7<=62;t7++) {
      for (t9=15;t9<=30;t9++) {
        for (t11=15;t11<=30;t11++) {
          DX[t7 - 31][t9 - 15][t11 - 15][t5] = (invstd[t5] * (DXnorm[t7 - 31][t9 - 15][t11 - 15][t5] - ((S1[t5] + (Xnorm[t7 - 31][t9 - 15][t11 - 15][t5] * S2[t5])) / ((float) 8192))));;
        }
      }
    }
  }
}
}

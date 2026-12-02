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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    invstd[t5] = (1.0f / sqrtf(bn_var[t5] + 0.00001));;
  }
  for (t4=0;t4<=3;t4++) {
    for (t5=8*t2;t5<=8*t2+7;t5++) {
      for (t7=8*t4;t7<=8*t4+7;t7++) {
        for (t9=0;t9<=31;t9++) {
          for (t11=0;t11<=31;t11++) {
            DXnorm[t7][t9][t11][t5] = (DY[t7][t9][t11][t5] * bn_gamma[t5]);;
          }
        }
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DB[t5] = 0.0f;;
  }
  for (t4=0;t4<=3;t4++) {
    for (t5=8*t2;t5<=8*t2+7;t5++) {
      for (t7=8*t4;t7<=8*t4+7;t7++) {
        for (t9=0;t9<=31;t9++) {
          for (t11=0;t11<=31;t11++) {
            DB[t5] += DY[t7][t9][t11][t5];;
          }
        }
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    DG[t5] = 0.0f;;
  }
  for (t4=0;t4<=3;t4++) {
    for (t5=8*t2;t5<=8*t2+7;t5++) {
      for (t7=8*t4;t7<=8*t4+7;t7++) {
        for (t9=0;t9<=31;t9++) {
          for (t11=0;t11<=31;t11++) {
            DG[t5] += (Xnorm[t7][t9][t11][t5] * DY[t7][t9][t11][t5]);;
          }
        }
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    S2[t5] = 0.0f;;
  }
  for (t4=0;t4<=3;t4++) {
    for (t5=8*t2;t5<=8*t2+7;t5++) {
      for (t7=8*t4;t7<=8*t4+7;t7++) {
        for (t9=0;t9<=31;t9++) {
          for (t11=0;t11<=31;t11++) {
            S2[t5] += (DXnorm[t7][t9][t11][t5] * Xnorm[t7][t9][t11][t5]);;
          }
        }
      }
    }
  }
  for (t5=8*t2;t5<=8*t2+7;t5++) {
    S1[t5] = 0.0f;;
  }
  for (t4=0;t4<=3;t4++) {
    for (t5=8*t2;t5<=8*t2+7;t5++) {
      for (t7=8*t4;t7<=8*t4+7;t7++) {
        for (t9=0;t9<=31;t9++) {
          for (t11=0;t11<=31;t11++) {
            S1[t5] += DXnorm[t7][t9][t11][t5];;
          }
        }
      }
    }
  }
  for (t4=0;t4<=3;t4++) {
    for (t5=8*t2;t5<=8*t2+7;t5++) {
      for (t7=8*t4;t7<=8*t4+7;t7++) {
        for (t9=0;t9<=31;t9++) {
          for (t11=0;t11<=31;t11++) {
            DX[t7][t9][t11][t5] = (invstd[t5] * (DXnorm[t7][t9][t11][t5] - ((S1[t5] + (Xnorm[t7][t9][t11][t5] * S2[t5])) / ((float) 32768))));;
          }
        }
      }
    }
  }
}
}

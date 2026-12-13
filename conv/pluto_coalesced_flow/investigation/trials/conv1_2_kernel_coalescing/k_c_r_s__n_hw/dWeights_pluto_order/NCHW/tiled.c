#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][32][3][3];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=2;t8++) {
      lbv=0;
      ubv=2;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        dW[t6][t7][t8][t9] = 0;;
      }
    }
  }
}
for (t3=0;t3<=1;t3++) {
  for (t7=0;t7<=372;t7++) {
    for (t8=0;t8<=31;t8++) {
      for (t9=24*t3;t9<=min(31,24*t3+23);t9++) {
        for (t10=0;t10<=2;t10++) {
          for (t11=max(0,ceild(8*t7-93,93));t11<=min(31,floord(8*t7+7,93));t11++) {
            for (t12=max(1023*t11,88*t7);t12<=min(1023*t11+1023,88*t7+87);t12++) {
              lbv=0;
              ubv=2;
#pragma ivdep
#pragma vector always
              for (t13=lbv;t13<=ubv;t13++) {
                dW[t8][t9][t10][t13] += (I[t11][t9][t10 + (-1023*t11+t12) / 32][((-1023*t11+t12) % 32) + t13] * dO[t11][t8][(-1023*t11+t12) / 32][(-1023*t11+t12) % 32]);;
              }
            }
          }
        }
      }
    }
  }
}
}

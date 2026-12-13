#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float dW[3][3][32][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t6=0;t6<=2;t6++) {
  for (t7=0;t7<=2;t7++) {
    for (t8=0;t8<=31;t8++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        dW[t6][t7][t8][t9] = 0;;
      }
    }
  }
}
for (t6=0;t6<=15;t6++) {
  for (t7=31*t6;t7<=31*t6+31;t7++) {
    for (t8=0;t8<=2;t8++) {
      for (t9=0;t9<=2;t9++) {
        for (t10=0;t10<=31;t10++) {
          for (t11=max(ceild(64*t7-31,31),64*t6);t11<=min(floord(64*t7+63,31),64*t6+63);t11++) {
            for (t12=max(31*t11,64*t7);t12<=min(31*t11+31,64*t7+63);t12++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t13=lbv;t13<=ubv;t13++) {
                dW[t8][t9][t10][t13] += (I[t11 / 32][(t11 % 32) + t8][t9 + (-31*t11+t12)][t10] * dO[t11 / 32][t11 % 32][(-31*t11+t12)][t13]);;
              }
            }
          }
        }
      }
    }
  }
}
}

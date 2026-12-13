#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float dW[3][96][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t3=0;t3<=2;t3++) {
  for (t5=0;t5<=2;t5++) {
    for (t6=32*t3;t6<=32*t3+31;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dW[t5][t6][t7] = 0;;
      }
    }
  }
}
for (t6=0;t6<=16;t6++) {
  for (t7=0;t7<=2;t7++) {
    for (t8=0;t8<=95;t8++) {
      for (t9=max(0,ceild(680*t6-341,341));t9<=min(31,floord(680*t6+679,341));t9++) {
        for (t10=max(2040*t6,1023*t9);t10<=min(2040*t6+2039,1023*t9+1023);t10++) {
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            dW[t7][t8][t11] += (I[t9][t7 + (-1023*t9+t10) / 32][((-1023*t9+t10) % 32) + t8 / 32][t8 % 32] * dO[t9][(-1023*t9+t10) / 32][(-1023*t9+t10) % 32][t11]);;
          }
        }
      }
    }
  }
}
}

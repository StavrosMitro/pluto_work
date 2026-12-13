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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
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
for (t3=0;t3<=11;t3++) {
  for (t5=0;t5<=3;t5++) {
    for (t6=31*t5;t6<=31*t5+31;t6++) {
      for (t7=max(ceild(31*t5+31*t6-1,2),16*t6-2);t7<=min(min(floord(31*t5+31*t6+58,2),496*t5+496),16*t6+15);t7++) {
        for (t8=0;t8<=2;t8++) {
          for (t9=8*t3;t9<=8*t3+7;t9++) {
            for (t10=max(max(max(ceild(8*t6-31,31),ceild(-248*t6+16*t7-248,31)),ceild(t7-62,62)),8*t5);t10<=min(min(floord(-248*t6+16*t7+15,31),floord(t7,62)),8*t5+7);t10++) {
              for (t11=max(max(ceild(16*t7-31*t10-31,31),31*t10),8*t6);t11<=min(min(floord(16*t7-31*t10+15,31),31*t10+31),8*t6+7);t11++) {
                for (t12=max(16*t7,31*t10+31*t11);t12<=min(16*t7+15,31*t10+31*t11+31);t12++) {
                  lbv=0;
                  ubv=31;
#pragma ivdep
#pragma vector always
                  for (t13=lbv;t13<=ubv;t13++) {
                    dW[t8][t9][t13] += (I[t10][t8 + (-31*t10+t11)][(-31*t10-31*t11+t12) + t9 / 32][t9 % 32] * dO[t10][(-31*t10+t11)][(-31*t10-31*t11+t12)][t13]);;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}
}

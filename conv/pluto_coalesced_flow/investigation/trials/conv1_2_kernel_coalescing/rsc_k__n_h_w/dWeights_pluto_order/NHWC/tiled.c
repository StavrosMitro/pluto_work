#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float dW[288][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=8;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      dW[t4][t5] = 0;;
    }
  }
}
for (t2=0;t2<=8;t2++) {
  for (t4=0;t4<=3;t4++) {
    for (t5=31*t4;t5<=31*t4+31;t5++) {
      for (t6=max(31*t4+31*t5,32*t5-4);t6<=min(min(992*t4+992,32*t5+31),31*t4+31*t5+58);t6++) {
        for (t7=32*t2;t7<=32*t2+31;t7++) {
          for (t8=max(max(max(ceild(8*t5-31,31),ceild(-248*t5+8*t6-248,31)),ceild(t6-124,124)),8*t4);t8<=min(min(floord(-248*t5+8*t6+7,31),floord(t6,124)),8*t4+7);t8++) {
            for (t9=max(max(ceild(8*t6-31*t8-31,31),8*t5),31*t8);t9<=min(min(floord(8*t6-31*t8+7,31),8*t5+7),31*t8+31);t9++) {
              for (t10=max(8*t6,31*t8+31*t9);t10<=min(8*t6+7,31*t8+31*t9+31);t10++) {
                lbv=0;
                ubv=31;
#pragma ivdep
#pragma vector always
                for (t11=lbv;t11<=ubv;t11++) {
                  dW[t7][t11] += (I[t8][(-31*t8+t9) + t7 / 96][(-31*t8-31*t9+t10) + t7 / 32 - 3 * (t7 / 96)][t7 % 32] * dO[t8][(-31*t8+t9)][(-31*t8-31*t9+t10)][t11]);;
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

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[12288][3];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=383;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=2;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      dW[t4][t5] = 0;;
    }
  }
}
for (t2=0;t2<=383;t2++) {
  for (t7=32*t2;t7<=32*t2+31;t7++) {
    for (t8=0;t8<=31;t8++) {
      for (t9=15*t8;t9<=15*t8+15;t9++) {
        for (t10=15*t8+15*t9;t10<=15*t8+15*t9+15;t10++) {
          lbv=0;
          ubv=2;
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            dW[t7][t11] += (I[t8][t7 / 3 - 64 * (t7 / 192)][(t7 % 3) + (-15*t8+t9)][t11 + (-15*t8-15*t9+t10)] * dO[t8][t7 / 192][(-15*t8+t9)][(-15*t8-15*t9+t10)]);;
          }
        }
      }
    }
  }
}
}

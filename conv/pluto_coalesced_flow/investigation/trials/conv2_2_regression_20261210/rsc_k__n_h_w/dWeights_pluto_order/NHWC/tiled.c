#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float dW[576][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=17;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      dW[t4][t5] = 0;;
    }
  }
}
for (t2=0;t2<=17;t2++) {
  for (t4=0;t4<=3;t4++) {
    for (t5=15*t4;t5<=15*t4+15;t5++) {
      for (t6=max(15*t4+15*t5,16*t5-2);t6<=min(min(240*t4+240,16*t5+15),15*t4+15*t5+28);t6++) {
        for (t7=32*t2;t7<=32*t2+31;t7++) {
          for (t8=max(max(max(ceild(8*t5-15,15),ceild(-120*t5+8*t6-120,15)),ceild(t6-30,30)),8*t4);t8<=min(min(floord(-120*t5+8*t6+7,15),floord(t6,30)),8*t4+7);t8++) {
            for (t9=max(max(ceild(8*t6-15*t8-15,15),8*t5),15*t8);t9<=min(min(floord(8*t6-15*t8+7,15),8*t5+7),15*t8+15);t9++) {
              for (t10=max(8*t6,15*t8+15*t9);t10<=min(8*t6+7,15*t8+15*t9+15);t10++) {
                lbv=0;
                ubv=63;
#pragma ivdep
#pragma vector always
                for (t11=lbv;t11<=ubv;t11++) {
                  dW[t7][t11] += (I[t8][(-15*t8+t9) + t7 / 192][(-15*t8-15*t9+t10) + t7 / 64 - 3 * (t7 / 192)][t7 % 64] * dO[t8][(-15*t8+t9)][(-15*t8-15*t9+t10)][t11]);;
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

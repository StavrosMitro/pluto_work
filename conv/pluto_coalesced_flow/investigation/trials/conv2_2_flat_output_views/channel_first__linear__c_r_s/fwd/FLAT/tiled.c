#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[2048][288];

void fwd_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=35;t3++) {
    for (t4=8*t3;t4<=8*t3+7;t4++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[64 * t5 - 2047 * (t5 / 32)][t4] = bias[t5 / 32];;
      }
    }
  }
}
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=35;t3++) {
    for (t4=0;t4<=7;t4++) {
      for (t5=2*t4;t5<=2*t4+2;t5++) {
        for (t6=max(6*t4,3*t5-1);t6<=min(6*t4+6,3*t5+2);t6++) {
          for (t7=8*t3;t7<=8*t3+7;t7++) {
            for (t8=max(max(ceild(4*t6-3,3),8*t4),4*t5-1);t8<=min(floord(4*t6+3,3),8*t4+7);t8++) {
              for (t9=max(max(8*t5,2*t8),4*t6-t8-1);t9<=min(min(8*t5+7,2*t8+2),4*t6-t8+3);t9++) {
                for (t10=max(8*t6,2*t8+2*t9);t10<=min(8*t6+7,2*t8+2*t9+2);t10++) {
                  lbv=32*t2;
                  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
                  for (t11=lbv;t11<=ubv;t11++) {
                    O[64 * t11 - 2047 * (t11 / 32)][t7] += (I[t11 % 32][t8][t7 + 18 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[t11 / 32][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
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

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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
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
  for (t4=0;t4<=63;t4++) {
    for (t5=15*t4;t5<=15*t4+15;t5++) {
      for (t6=32*t2;t6<=32*t2+31;t6++) {
        for (t7=max(ceild(8*t5-15,15),8*t4);t7<=min(floord(8*t5+7,15),8*t4+7);t7++) {
          for (t8=max(8*t5,15*t7);t8<=min(8*t5+7,15*t7+15);t8++) {
            lbv=0;
            ubv=63;
#pragma ivdep
#pragma vector always
            for (t9=lbv;t9<=ubv;t9++) {
              dW[t6][t9] += (I[t7 / 16][(t7 % 16) + t6 / 192][(-15*t7+t8) + t6 / 64 - 3 * (t6 / 192)][t6 % 64] * dO[t7 / 16][t7 % 16][(-15*t7+t8)][t9]);;
            }
          }
        }
      }
    }
  }
}
}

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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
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
for (t5=0;t5<=15;t5++) {
  for (t6=0;t6<=2;t6++) {
    for (t7=0;t7<=95;t7++) {
      for (t8=2048*t5;t8<=2048*t5+2047;t8++) {
        lbv=0;
        ubv=31;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          dW[t6][t7][t9] += (I[t8 / 1024][t6 + t8 / 32 - 32 * (t8 / 1024)][(t8 % 32) + t7 / 32][t7 % 32] * dO[t8 / 1024][t8 / 32 - 32 * (t8 / 1024)][t8 % 32][t9]);;
        }
      }
    }
  }
}
}

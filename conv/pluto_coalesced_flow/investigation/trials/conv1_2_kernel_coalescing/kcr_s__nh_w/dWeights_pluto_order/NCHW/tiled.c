#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[3072][3];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=95;t2++) {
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
for (t2=0;t2<=95;t2++) {
  for (t4=0;t4<=127;t4++) {
    for (t5=31*t4;t5<=31*t4+31;t5++) {
      for (t6=32*t2;t6<=32*t2+31;t6++) {
        for (t7=max(ceild(8*t5-31,31),8*t4);t7<=min(floord(8*t5+7,31),8*t4+7);t7++) {
          for (t8=max(8*t5,31*t7);t8<=min(8*t5+7,31*t7+31);t8++) {
            lbv=0;
            ubv=2;
#pragma ivdep
#pragma vector always
            for (t9=lbv;t9<=ubv;t9++) {
              dW[t6][t9] += (I[t7 / 32][t6 / 3 - 32 * (t6 / 96)][(t6 % 3) + (t7 % 32)][t9 + (-31*t7+t8)] * dO[t7 / 32][t6 / 96][t7 % 32][(-31*t7+t8)]);;
            }
          }
        }
      }
    }
  }
}
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][3];
float dW[27][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t4=0;t4<=26;t4++) {
  lbv=0;
  ubv=31;
#pragma ivdep
#pragma vector always
  for (t5=lbv;t5<=ubv;t5++) {
    dW[t4][t5] = 0;;
  }
}
for (t4=0;t4<=4095;t4++) {
  for (t5=0;t5<=26;t5++) {
    for (t6=8*t4;t6<=8*t4+7;t6++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dW[t5][t7] += (I[t6 / 1024][t5 / 9 + t6 / 32 - 32 * (t6 / 1024)][(t6 % 32) + t5 / 3 - 3 * (t5 / 9)][t5 % 3] * dO[t6 / 1024][t6 / 32 - 32 * (t6 / 1024)][t6 % 32][t7]);;
      }
    }
  }
}
}

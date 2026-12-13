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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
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
for (t6=0;t6<=26;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=1023*t7;t8<=1023*t7+1023;t8++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        dW[t6][t9] += (I[t7][t6 / 9 + (-1023*t7+t8) / 32][((-1023*t7+t8) % 32) + t6 / 3 - 3 * (t6 / 9)][t6 % 3] * dO[t7][(-1023*t7+t8) / 32][(-1023*t7+t8) % 32][t9]);;
      }
    }
  }
}
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[9216];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=287;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    dW[t3] = 0;;
  }
}
for (t2=0;t2<=287;t2++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=1023*t5;t6<=1023*t5+1023;t6++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dW[t7] += (I[t5][t7 / 9 - 32 * (t7 / 288)][t7 / 3 - 3 * (t7 / 9) + (-1023*t5+t6) / 32][(t7 % 3) + ((-1023*t5+t6) % 32)] * dO[t5][t7 / 288][(-1023*t5+t6) / 32][(-1023*t5+t6) % 32]);;
      }
    }
  }
}
}

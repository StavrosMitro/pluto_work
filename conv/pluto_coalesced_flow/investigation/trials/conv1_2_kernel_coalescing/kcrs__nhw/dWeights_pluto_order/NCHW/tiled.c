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
  int t1, t2, t3, t4, t5;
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
  for (t3=0;t3<=4095;t3++) {
    for (t4=8*t3;t4<=8*t3+7;t4++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        dW[t5] += (I[t4 / 1024][t5 / 9 - 32 * (t5 / 288)][t5 / 3 - 3 * (t5 / 9) + t4 / 32 - 32 * (t4 / 1024)][(t5 % 3) + (t4 % 32)] * dO[t4 / 1024][t5 / 288][t4 / 32 - 32 * (t4 / 1024)][t4 % 32]);;
      }
    }
  }
}
}

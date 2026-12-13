#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[9216];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=287;t1++) {
  for (t4=0;t4<=31;t4++) {
    for (t5=1023*t4;t5<=1023*t4+1023;t5++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        dW[t6] += (I[t4][t6 / 9 - 32 * (t6 / 288)][t6 / 3 - 3 * (t6 / 9) + (-1023*t4+t5) / 32][(t6 % 3) + ((-1023*t4+t5) % 32)] * dO[t4][t6 / 288][(-1023*t4+t5) / 32][(-1023*t4+t5) % 32]);;
      }
    }
  }
}
}

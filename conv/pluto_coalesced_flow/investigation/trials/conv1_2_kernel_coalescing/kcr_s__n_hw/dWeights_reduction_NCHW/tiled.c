#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[3072][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=95;t1++) {
  for (t5=32*t1;t5<=32*t1+31;t5++) {
    for (t6=0;t6<=31;t6++) {
      for (t7=1023*t6;t7<=1023*t6+1023;t7++) {
        lbv=0;
        ubv=2;
#pragma ivdep
#pragma vector always
        for (t8=lbv;t8<=ubv;t8++) {
          dW[t5][t8] += (I[t6][t5 / 3 - 32 * (t5 / 96)][(t5 % 3) + (-1023*t6+t7) / 32][((-1023*t6+t7) % 32) + t8] * dO[t6][t5 / 96][(-1023*t6+t7) / 32][(-1023*t6+t7) % 32]);;
        }
      }
    }
  }
}
}

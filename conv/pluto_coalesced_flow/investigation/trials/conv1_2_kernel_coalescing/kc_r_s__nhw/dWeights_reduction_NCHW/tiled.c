#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[1024][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t4=0;t4<=15;t4++) {
    for (t5=32*t1;t5<=32*t1+31;t5++) {
      for (t6=0;t6<=2;t6++) {
        for (t7=2048*t4;t7<=2048*t4+2047;t7++) {
          lbv=0;
          ubv=2;
#pragma ivdep
#pragma vector always
          for (t8=lbv;t8<=ubv;t8++) {
            dW[t5][t6][t8] += (I[t7 / 1024][t5 % 32][t6 + t7 / 32 - 32 * (t7 / 1024)][(t7 % 32) + t8] * dO[t7 / 1024][t5 / 32][t7 / 32 - 32 * (t7 / 1024)][t7 % 32]);;
          }
        }
      }
    }
  }
}
}

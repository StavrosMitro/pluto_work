#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][288];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0], sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t4=0;t4<=31;t4++) {
  for (t5=0;t5<=287;t5++) {
    for (t6=0;t6<=32767;t6++) {
      dW[t4][t5] += (I[t6 / 1024][t5 / 9][t5 / 3 - 3 * (t5 / 9) + t6 / 32 - 32 * (t6 / 1024)][(t5 % 3) + (t6 % 32)] * dO[t6 / 1024][t4][t6 / 32 - 32 * (t6 / 1024)][t6 % 32]);;
    }
  }
}
}

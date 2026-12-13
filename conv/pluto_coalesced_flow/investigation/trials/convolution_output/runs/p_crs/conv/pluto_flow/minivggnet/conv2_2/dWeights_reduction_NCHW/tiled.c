#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][576];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0], sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    for (t5=0;t5<=575;t5++) {
      for (t6=0;t6<=8191;t6++) {
        dW[t4][t5] += (I[t6 / 256][t5 / 9][t5 / 3 - 3 * (t5 / 9) + t6 / 16 - 16 * (t6 / 256)][(t5 % 3) + (t6 % 16)] * dO[t6 / 256][t4][t6 / 16 - 16 * (t6 / 256)][t6 % 16]);;
      }
    }
  }
}
}

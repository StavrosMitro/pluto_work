#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[36864];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=1151;t1++) {
  for (t4=0;t4<=31;t4++) {
    for (t5=255*t4;t5<=255*t4+255;t5++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        dW[t6] += (I[t4][t6 / 9 - 64 * (t6 / 576)][t6 / 3 - 3 * (t6 / 9) + (-255*t4+t5) / 16][(t6 % 3) + ((-255*t4+t5) % 16)] * dO[t4][t6 / 576][(-255*t4+t5) / 16][(-255*t4+t5) % 16]);;
      }
    }
  }
}
}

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

  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=1151;t1++) {
  for (t2=0;t2<=1023;t2++) {
    for (t3=8*t2;t3<=8*t2+7;t3++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        dW[t4] += (I[t3 / 256][t4 / 9 - 64 * (t4 / 576)][t4 / 3 - 3 * (t4 / 9) + t3 / 16 - 16 * (t3 / 256)][(t4 % 3) + (t3 % 16)] * dO[t3 / 256][t4 / 576][t3 / 16 - 16 * (t3 / 256)][t3 % 16]);;
      }
    }
  }
}
}

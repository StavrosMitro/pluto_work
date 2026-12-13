#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[2048][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0], sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=63;t1++) {
  for (t4=0;t4<=5;t4++) {
    for (t5=32*t1;t5<=32*t1+31;t5++) {
      for (t6=0;t6<=2;t6++) {
        for (t7=0;t7<=2;t7++) {
          for (t8=1448*t4;t8<=min(8191,1448*t4+1447);t8++) {
            dW[t5][t6][t7] += (I[t8 / 256][t5 % 32][t6 + t8 / 16 - 16 * (t8 / 256)][(t8 % 16) + t7] * dO[t8 / 256][t5 / 32][t8 / 16 - 16 * (t8 / 256)][t8 % 16]);;
          }
        }
      }
    }
  }
}
}

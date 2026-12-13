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
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t3=0;t3<=1023;t3++) {
      for (t4=32*t1;t4<=32*t1+31;t4++) {
        for (t5=8*t3;t5<=8*t3+7;t5++) {
          lbv=512*t2;
          ubv=min(575,512*t2+511);
#pragma ivdep
#pragma vector always
          for (t6=lbv;t6<=ubv;t6++) {
            dW[t4][t6] += (I[t5 / 256][t6 / 9][t6 / 3 - 3 * (t6 / 9) + t5 / 16 - 16 * (t5 / 256)][(t6 % 3) + (t5 % 16)] * dO[t5 / 256][t4][t5 / 16 - 16 * (t5 / 256)][t5 % 16]);;
          }
        }
      }
    }
  }
}
}

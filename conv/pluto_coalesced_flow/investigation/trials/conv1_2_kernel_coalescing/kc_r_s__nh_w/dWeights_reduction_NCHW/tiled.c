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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=32*t1;t6<=32*t1+31;t6++) {
      for (t7=0;t7<=2;t7++) {
        for (t8=max(0,ceild(1024*t5-31,31));t8<=min(1023,floord(1024*t5+1023,31));t8++) {
          for (t9=max(1024*t5,31*t8);t9<=min(1024*t5+1023,31*t8+31);t9++) {
            lbv=0;
            ubv=2;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              dW[t6][t7][t10] += (I[t8 / 32][t6 % 32][(t8 % 32) + t7][t10 + (-31*t8+t9)] * dO[t8 / 32][t6 / 32][t8 % 32][(-31*t8+t9)]);;
            }
          }
        }
      }
    }
  }
}
}

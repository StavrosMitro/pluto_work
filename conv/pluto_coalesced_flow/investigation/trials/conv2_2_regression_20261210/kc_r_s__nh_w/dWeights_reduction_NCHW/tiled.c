#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[4096][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=127;t1++) {
  for (t5=0;t5<=7;t5++) {
    for (t6=32*t1;t6<=32*t1+31;t6++) {
      for (t7=0;t7<=2;t7++) {
        for (t8=max(0,ceild(1024*t5-15,15));t8<=min(511,floord(1024*t5+1023,15));t8++) {
          for (t9=max(1024*t5,15*t8);t9<=min(1024*t5+1023,15*t8+15);t9++) {
            lbv=0;
            ubv=2;
#pragma ivdep
#pragma vector always
            for (t10=lbv;t10<=ubv;t10++) {
              dW[t6][t7][t10] += (I[t8 / 16][t6 % 64][(t8 % 16) + t7][t10 + (-15*t8+t9)] * dO[t8 / 16][t6 / 64][t8 % 16][(-15*t8+t9)]);;
            }
          }
        }
      }
    }
  }
}
}

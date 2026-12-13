#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][64][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t6=0;t6<=40;t6++) {
      for (t7=32*t1;t7<=32*t1+31;t7++) {
        for (t8=48*t2;t8<=min(63,48*t2+47);t8++) {
          for (t9=0;t9<=2;t9++) {
            for (t10=0;t10<=2;t10++) {
              for (t11=max(0,ceild(40*t6-51,51));t11<=min(31,floord(40*t6+39,51));t11++) {
                for (t12=max(255*t11,200*t6);t12<=min(255*t11+255,200*t6+199);t12++) {
                  dW[t7][t8][t9][t10] += (I[t11][t8][t9 + (-255*t11+t12) / 16][((-255*t11+t12) % 16) + t10] * dO[t11][t7][(-255*t11+t12) / 16][(-255*t11+t12) % 16]);;
                }
              }
            }
          }
        }
      }
    }
  }
}
}

#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][32][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t6=0;t6<=163;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=31;t8++) {
      for (t9=0;t9<=2;t9++) {
        for (t10=0;t10<=2;t10++) {
          for (t11=max(0,ceild(200*t6-1023,1023));t11<=min(31,floord(200*t6+199,1023));t11++) {
            for (t12=max(1023*t11,200*t6);t12<=min(1023*t11+1023,200*t6+199);t12++) {
              dW[t7][t8][t9][t10] += (I[t11][t8][t9 + (-1023*t11+t12) / 32][((-1023*t11+t12) % 32) + t10] * dO[t11][t7][(-1023*t11+t12) / 32][(-1023*t11+t12) % 32]);;
            }
          }
        }
      }
    }
  }
}
}

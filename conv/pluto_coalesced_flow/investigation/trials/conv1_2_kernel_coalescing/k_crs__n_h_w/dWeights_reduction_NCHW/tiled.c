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
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t3=0;t3<=1;t3++) {
  for (t4=ceild(62*t3-2,3);t4<=floord(62*t3+62,3);t4++) {
    for (t5=max(max(ceild(1984*t3-2,3),ceild(62*t3+93*t4-2,3)),32*t4-2);t5<=min(floord(1984*t3+1984,3),32*t4+31);t5++) {
      for (t6=0;t6<=31;t6++) {
        for (t7=max(max(max(ceild(24*t4-31,31),ceild(-744*t4+24*t5-744,31)),ceild(3*t5-124,124)),16*t3);t7<=min(min(floord(-744*t4+24*t5+23,31),floord(3*t5+2,124)),16*t3+15);t7++) {
          for (t8=max(max(ceild(24*t5-31*t7-31,31),24*t4),31*t7);t8<=min(min(floord(24*t5-31*t7+23,31),24*t4+23),31*t7+31);t8++) {
            for (t9=max(24*t5,31*t7+31*t8);t9<=min(24*t5+23,31*t7+31*t8+31);t9++) {
              lbv=0;
              ubv=287;
#pragma ivdep
#pragma vector always
              for (t10=lbv;t10<=ubv;t10++) {
                dW[t6][t10] += (I[t7][t10 / 9][(-31*t7+t8) + t10 / 3 - 3 * (t10 / 9)][(t10 % 3) + (-31*t7-31*t8+t9)] * dO[t7][t6][(-31*t7+t8)][(-31*t7-31*t8+t9)]);;
              }
            }
          }
        }
      }
    }
  }
}
}

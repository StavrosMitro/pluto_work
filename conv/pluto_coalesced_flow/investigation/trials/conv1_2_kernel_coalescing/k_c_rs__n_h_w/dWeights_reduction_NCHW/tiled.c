#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][32][9];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t4=0;t4<=1;t4++) {
    for (t5=ceild(62*t4-2,3);t5<=floord(62*t4+62,3);t5++) {
      for (t6=max(max(ceild(1984*t4-2,3),ceild(62*t4+93*t5-2,3)),32*t5-2);t6<=min(floord(1984*t4+1984,3),32*t5+31);t6++) {
        for (t7=0;t7<=31;t7++) {
          for (t8=8*t2;t8<=8*t2+7;t8++) {
            for (t9=max(max(max(ceild(24*t5-31,31),ceild(-744*t5+24*t6-744,31)),ceild(3*t6-124,124)),16*t4);t9<=min(min(floord(-744*t5+24*t6+23,31),floord(3*t6+2,124)),16*t4+15);t9++) {
              for (t10=max(max(ceild(24*t6-31*t9-31,31),24*t5),31*t9);t10<=min(min(floord(24*t6-31*t9+23,31),24*t5+23),31*t9+31);t10++) {
                for (t11=max(24*t6,31*t9+31*t10);t11<=min(24*t6+23,31*t9+31*t10+31);t11++) {
                  lbv=0;
                  ubv=8;
#pragma ivdep
#pragma vector always
                  for (t12=lbv;t12<=ubv;t12++) {
                    dW[t7][t8][t12] += (I[t9][t8][(-31*t9+t10) + t12 / 3][(t12 % 3) + (-31*t9-31*t10+t11)] * dO[t9][t7][(-31*t9+t10)][(-31*t9-31*t10+t11)]);;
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
}

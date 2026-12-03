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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t5=0;t5<=1;t5++) {
    for (t6=31*t5;t6<=min(-t5+42,31*t5+31);t6++) {
      for (t7=max(31*t5+31*t6,32*t6-2);t7<=min(min(min(1322,992*t5+992),32*t6+31),31*t5+31*t6+60);t7++) {
        for (t8=0;t8<=31;t8++) {
          for (t9=16*t2;t9<=16*t2+15;t9++) {
            for (t10=0;t10<=2;t10++) {
              for (t11=0;t11<=2;t11++) {
                for (t12=max(max(max(ceild(24*t6-31,31),ceild(-744*t6+24*t7-744,31)),ceild(3*t7-124,124)),24*t5);t12<=min(min(min(31,floord(-744*t6+24*t7+23,31)),floord(3*t7+2,124)),24*t5+23);t12++) {
                  for (t13=max(max(ceild(24*t7-31*t12-31,31),31*t12),24*t6);t13<=min(min(floord(24*t7-31*t12+23,31),31*t12+31),24*t6+23);t13++) {
                    for (t14=max(24*t7,31*t12+31*t13);t14<=min(24*t7+23,31*t12+31*t13+31);t14++) {
                      dW[t8][t9][t10][t11] += (I[t12][t9][t10 + (-31*t12+t13)][t11 + (-31*t12-31*t13+t14)] * dO[t12][t8][(-31*t12+t13)][(-31*t12-31*t13+t14)]);;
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
}

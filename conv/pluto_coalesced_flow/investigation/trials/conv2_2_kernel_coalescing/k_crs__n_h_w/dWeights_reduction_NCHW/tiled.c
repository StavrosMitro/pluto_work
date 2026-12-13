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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=1;t2++) {
    for (t3=0;t3<=1;t3++) {
      for (t4=10*t3;t4<=10*t3+10;t4++) {
        for (t5=max(160*t3,16*t4-1);t5<=min(160*t3+160,16*t4+15);t5++) {
          for (t6=32*t1;t6<=32*t1+31;t6++) {
            for (t7=max(ceild(t5-10,10),16*t3);t7<=min(floord(t5,10),16*t3+15);t7++) {
              for (t8=max(max(ceild(8*t5-5*t7-5,5),24*t4),15*t7);t8<=min(min(floord(8*t5-5*t7+7,5),24*t4+23),15*t7+15);t8++) {
                for (t9=max(24*t5,15*t7+15*t8);t9<=min(24*t5+23,15*t7+15*t8+15);t9++) {
                  lbv=512*t2;
                  ubv=min(575,512*t2+511);
#pragma ivdep
#pragma vector always
                  for (t10=lbv;t10<=ubv;t10++) {
                    dW[t6][t10] += (I[t7][t10 / 9][(-15*t7+t8) + t10 / 3 - 3 * (t10 / 9)][(t10 % 3) + (-15*t7-15*t8+t9)] * dO[t7][t6][(-15*t7+t8)][(-15*t7-15*t8+t9)]);;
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

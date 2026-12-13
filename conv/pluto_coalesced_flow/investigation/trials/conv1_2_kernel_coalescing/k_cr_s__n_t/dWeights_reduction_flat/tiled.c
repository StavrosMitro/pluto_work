#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memcpy_vec.h"
#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, coalesced spatial axes and KCRS dW. */
float I_raw[32][32][32][32];
float dO_raw[32][32][32][32];
float I[32][32][1158];
float dO[32][32][1088];
float dW[32][96][3];

void pad_dWeights_FLAT(void)
{
    /* I has an 34 x 34 padded plane plus two trailing guard elements. */
    memset_vectorized_zero_f32(&I[0][0][0], sizeof(I) / sizeof(float));
    /* Positions 32 and 33 of each dO row stay zero. */
    memset_vectorized_zero_f32(&dO[0][0][0], sizeof(dO) / sizeof(float));
    for (int n = 0; n < 32; ++n) {
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&I[n][c][34 * (h + 1) + 1], I_raw[n][c][h],
                                      sizeof(I_raw[n][c][h]) / sizeof(float));
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&dO[n][k][34 * h], dO_raw[n][k][h],
                                      sizeof(dO_raw[n][k][h]) / sizeof(float));
    }
}

void dWeights_FLAT(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t5=0;t5<=241;t5++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=0;t7<=95;t7++) {
      for (t8=max(0,ceild(144*t5-1087,1087));t8<=min(31,floord(144*t5+143,1087));t8++) {
        for (t9=max(144*t5,1087*t8);t9<=min(144*t5+143,1087*t8+1087);t9++) {
          lbv=0;
          ubv=2;
#pragma ivdep
#pragma vector always
          for (t10=lbv;t10<=ubv;t10++) {
            dW[t6][t7][t10] += (I[t8][t7 / 3][34 * (t7 % 3) + t10 + (-1087*t8+t9)] * dO[t8][t6][(-1087*t8+t9)]);;
          }
        }
      }
    }
  }
}
}

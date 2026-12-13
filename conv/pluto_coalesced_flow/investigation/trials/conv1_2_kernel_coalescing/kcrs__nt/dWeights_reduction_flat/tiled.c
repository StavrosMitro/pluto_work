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
float dW[9216];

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

  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=287;t1++) {
  for (t2=0;t2<=4351;t2++) {
    for (t3=8*t2;t3<=8*t2+7;t3++) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        dW[t4] += (I[t3 / 1088][t4 / 9 - 32 * (t4 / 288)][(t3 % 1088) + t4 + 31 * (t4 / 3) - 102 * (t4 / 9)] * dO[t3 / 1088][t4 / 288][t3 % 1088]);;
      }
    }
  }
}
}

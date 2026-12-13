#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../memcpy_vec.h"
#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, coalesced spatial axes and KCRS dW. */
float I_raw[32][64][16][16];
float dO_raw[32][64][16][16];
float I[32][64][326];
float dO[32][64][288];
float dW[64][64][3][3];

void pad_dWeights_FLAT(void)
{
    /* I has an 18 x 18 padded plane plus two trailing guard elements. */
    memset_vectorized_zero_f32(&I[0][0][0], sizeof(I) / sizeof(float));
    /* Positions 16 and 17 of each dO row stay zero. */
    memset_vectorized_zero_f32(&dO[0][0][0], sizeof(dO) / sizeof(float));
    for (int n = 0; n < 32; ++n) {
        for (int c = 0; c < 64; ++c)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&I[n][c][18 * (h + 1) + 1], I_raw[n][c][h],
                                      sizeof(I_raw[n][c][h]) / sizeof(float));
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][18 * h], dO_raw[n][k][h],
                                      sizeof(dO_raw[n][k][h]) / sizeof(float));
    }
}

void dWeights_FLAT(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=7;t2++) {
    for (t5=0;t5<=3;t5++) {
      for (t6=287*t5;t6<=287*t5+287;t6++) {
        for (t7=32*t1;t7<=32*t1+31;t7++) {
          for (t8=8*t2;t8<=8*t2+7;t8++) {
            for (t9=0;t9<=2;t9++) {
              for (t10=max(ceild(8*t6-287,287),8*t5);t10<=min(floord(8*t6+7,287),8*t5+7);t10++) {
                for (t11=max(287*t10,8*t6);t11<=min(287*t10+287,8*t6+7);t11++) {
                  lbv=0;
                  ubv=2;
#pragma ivdep
#pragma vector always
                  for (t12=lbv;t12<=ubv;t12++) {
                    dW[t7][t8][t9][t12] += (I[t10][t8][18 * t9 + t12 + (-287*t10+t11)] * dO[t10][t7][(-287*t10+t11)]);;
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

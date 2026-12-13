#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv2_2 dInput, batch 32, TileMind's padded spatial stream and KCRS weights. */
float dO_raw[32][64][16][16];
float dO[32][64][326];
float W[64][64][3][3];
float dI[2048][288];

void pad_dO_FLAT(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][18 * (h + 1) + 1], dO_raw[n][k][h], 16);
}

void dInput_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  for (t3=0;t3<=35;t3++) {
    for (t4=8*t3;t4<=8*t3+7;t4++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        dI[64 * t5 - 2047 * (t5 / 32)][t4] = 0;;
      }
    }
  }
}
for (t2=0;t2<=63;t2++) {
  for (t6=0;t6<=287;t6++) {
    for (t7=0;t7<=63;t7++) {
      for (t8=8*t7;t8<=8*t7+8;t8++) {
        lbv=32*t2;
        ubv=32*t2+31;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          dI[64 * t9 - 2047 * (t9 / 32)][t6] += (dO[t9 % 32][t7][-(5 * ((-8*t7+t8) % 3)) + t6 + 6 * (-8*t7+t8)] * W[t7][t9 / 32][-((-8*t7+t8) / 3) + 2][-((-8*t7+t8) % 3) + 2]);;
        }
      }
    }
  }
}
}

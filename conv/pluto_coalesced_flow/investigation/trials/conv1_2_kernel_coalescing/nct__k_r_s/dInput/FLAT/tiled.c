#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv1_2 dInput, batch 32, TileMind's padded spatial stream and KCRS weights. */
float dO_raw[32][32][32][32];
float dO[32][32][1158];
float W[32][32][3][3];
float dI[1114112];

void pad_dO_FLAT(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&dO[n][k][34 * (h + 1) + 1], dO_raw[n][k][h], 32);
}

void dInput_FLAT(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=34815;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    dI[t3] = 0;;
  }
}
for (t2=0;t2<=34815;t2++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=2*t6;t7<=2*t6+2;t7++) {
      for (t8=2*t6+2*t7;t8<=2*t6+2*t7+2;t8++) {
        lbv=32*t2;
        ubv=32*t2+31;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          dI[t9] += (dO[t9 / 34816][t6][(t9 % 1088) + 34 * (-2*t6+t7) + (-2*t6-2*t7+t8)] * W[t6][t9 / 1088 - 32 * (t9 / 34816)][-(-2*t6+t7) + 2][-(-2*t6-2*t7+t8) + 2]);;
        }
      }
    }
  }
}
}

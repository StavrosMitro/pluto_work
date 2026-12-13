#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv2_2 dInput, batch 32, NCHW layout, KCRS weights. */
float dO_raw[32][64][16][16];
float dO[32][64][18][18];
float W[64][64][3][3];
float dI[32][64][16][16];

void pad_dO_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][h + 1][1], dO_raw[n][k][h], 16);
}

void dInput_NCHW(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t3=0;t3<=1;t3++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=32*t3;t7<=32*t3+31;t7++) {
      for (t8=0;t8<=15;t8++) {
        lbv=0;
        ubv=15;
#pragma ivdep
#pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          dI[t6][t7][t8][t9] = 0;;
        }
      }
    }
  }
}
for (t3=0;t3<=2;t3++) {
  for (t6=0;t6<=1;t6++) {
    for (t7=ceild(48*t6-10,11);t7<=min(5,floord(48*t6+48,11));t7++) {
      for (t8=0;t8<=31;t8++) {
        for (t9=24*t3;t9<=min(63,24*t3+23);t9++) {
          for (t10=0;t10<=15;t10++) {
            for (t11=max(48*t6,11*t7-1);t11<=min(min(63,48*t6+47),11*t7+10);t11++) {
              for (t12=max(8*t11,88*t7);t12<=min(8*t11+8,88*t7+87);t12++) {
                lbv=0;
                ubv=15;
#pragma ivdep
#pragma vector always
                for (t13=lbv;t13<=ubv;t13++) {
                  dI[t8][t9][t10][t13] += (dO[t8][t11][t10 + (-8*t11+t12) / 3][((-8*t11+t12) % 3) + t13] * W[t11][t9][-((-8*t11+t12) / 3) + 2][-((-8*t11+t12) % 3) + 2]);;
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

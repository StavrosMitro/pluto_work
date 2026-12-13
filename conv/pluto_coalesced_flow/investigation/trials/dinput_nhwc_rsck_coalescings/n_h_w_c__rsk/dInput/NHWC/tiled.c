#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv2_2 dInput, batch 32, NHWC layout, RSCK weights. */
float dO_raw[32][16][16][64];
float dO[32][18][18][64];
float W[3][3][64][64];
static float W_rot[3][3][64][64];
float dI[32][16][16][64];

void pad_dO_data(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            memcpy_vectorized_f32(&dO[n][h + 1][1][0], &dO_raw[n][h][0][0], 16 * 64);
}

void prepare_dinput_weights(void)
{
    /* Rotate the spatial taps by 180 degrees in RSCK layout. */
    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int c = 0; c < 64; ++c)
                for (int k = 0; k < 64; ++k)
                    W_rot[r][s][c][k] = W[2 - r][2 - s][c][k];
}

void pad_dO_NHWC(void)
{
    pad_dO_data();
    prepare_dinput_weights();
}

void dInput_NHWC(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=15;t7++) {
    for (t8=0;t8<=15;t8++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        dI[t6][t7][t8][t9] = 0;;
      }
    }
  }
}
for (t5=0;t5<=1;t5++) {
  for (t6=0;t6<=1;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=0;t8<=15;t8++) {
        for (t9=0;t9<=15;t9++) {
          for (t10=48*t5;t10<=min(63,48*t5+47);t10++) {
            for (t11=512*t6;t11<=min(575,512*t6+511);t11++) {
              dI[t7][t8][t9][t10] += (dO[t7][t8 + t11 / 192][t9 + t11 / 64 - 3 * (t11 / 192)][t11 % 64] * W_rot[t11 / 192][t11 / 64 - 3 * (t11 / 192)][t10][t11 % 64]);;
            }
          }
        }
      }
    }
  }
}
}

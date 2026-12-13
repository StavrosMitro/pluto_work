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
float dI[512][16][64];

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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t4=0;t4<=1;t4++) {
    if (t4 == 0) {
      for (t5=32*t1;t5<=32*t1+31;t5++) {
        for (t6=0;t6<=15;t6++) {
          for (t7=0;t7<=63;t7++) {
            dI[t5][t6][t7] = 0;;
            for (t8=0;t8<=511;t8++) {
              dI[t5][t6][t7] += (dO[t5 / 16][(t5 % 16) + t8 / 192][t6 + t8 / 64 - 3 * (t8 / 192)][t8 % 64] * W_rot[t8 / 192][t8 / 64 - 3 * (t8 / 192)][t7][t8 % 64]);;
            }
          }
        }
      }
    }
    if (t4 == 1) {
      for (t5=32*t1;t5<=32*t1+31;t5++) {
        for (t6=0;t6<=15;t6++) {
          for (t7=0;t7<=63;t7++) {
            for (t8=512;t8<=575;t8++) {
              dI[t5][t6][t7] += (dO[t5 / 16][(t5 % 16) + t8 / 192][t6 + t8 / 64 - 3 * (t8 / 192)][t8 % 64] * W_rot[t8 / 192][t8 / 64 - 3 * (t8 / 192)][t7][t8 % 64]);;
            }
          }
        }
      }
    }
  }
}
}

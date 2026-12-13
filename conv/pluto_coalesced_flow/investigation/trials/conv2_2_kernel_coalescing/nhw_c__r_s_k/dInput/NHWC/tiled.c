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
float dI[8192][64];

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
for (t2=0;t2<=255;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      dI[t4][t5] = 0;;
    }
  }
}
for (t2=0;t2<=255;t2++) {
  for (t3=0;t3<=7;t3++) {
    for (t6=0;t6<=1;t6++) {
      for (t7=32*t2;t7<=32*t2+31;t7++) {
        for (t8=8*t3;t8<=8*t3+7;t8++) {
          for (t9=max(0,ceild(512*t6-189,189));t9<=2;t9++) {
            for (t10=max(ceild(512*t6-63*t9-63,63),2*t9);t10<=2*t9+2;t10++) {
              for (t11=max(512*t6,63*t9+63*t10);t11<=min(512*t6+511,63*t9+63*t10+63);t11++) {
                dI[t7][t8] += (dO[t7 / 256][t9 + t7 / 16 - 16 * (t7 / 256)][(t7 % 16) + (-2*t9+t10)][(-63*t9-63*t10+t11)] * W_rot[t9][(-2*t9+t10)][t8][(-63*t9-63*t10+t11)]);;
              }
            }
          }
        }
      }
    }
  }
}
}

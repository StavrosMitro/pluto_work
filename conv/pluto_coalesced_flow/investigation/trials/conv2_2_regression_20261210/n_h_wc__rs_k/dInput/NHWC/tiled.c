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
static float W_RSKC[3][3][64][64];
float dI[32][16][1024];

void pad_dO_data(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            memcpy_vectorized_f32(&dO[n][h + 1][1][0], &dO_raw[n][h][0][0], 16 * 64);
}

void prepare_dinput_weights(void)
{
    /* Rotate the taps and pack contiguous input channels for the MAC. */
#if defined(__riscv_vector)
    const ptrdiff_t dst_stride = 64 * sizeof(float);
    const size_t span = 64;
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma" : "=r"(vl) : "r"(span));

    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int c = 0; c < 64; ++c)
                for (size_t k = 0; k < span; k += vl) {
                    const float *src = &W[2 - r][2 - s][c][k];
                    float *dst = &W_RSKC[r][s][k][c];
                    asm volatile("vle32.v v4, (%0)\n\t"
                                 "vsse32.v v4, (%1), %2"
                                 :: "r"(src), "r"(dst), "r"(dst_stride)
                                 : "v4", "v5", "v6", "v7", "memory");
                }
#else
    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int k = 0; k < 64; ++k)
                for (int c = 0; c < 64; ++c)
                    W_RSKC[r][s][k][c] = W[2 - r][2 - s][c][k];
#endif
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
for (t4=0;t4<=1;t4++) {
  for (t5=0;t5<=31;t5++) {
    for (t6=0;t6<=15;t6++) {
      lbv=512*t4;
      ubv=512*t4+511;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        dI[t5][t6][t7] = 0;;
      }
    }
  }
}
for (t4=0;t4<=1;t4++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=15;t8++) {
      for (t9=0;t9<=8;t9++) {
        for (t10=63*t9;t10<=63*t9+63;t10++) {
          lbv=512*t4;
          ubv=512*t4+511;
#pragma ivdep
#pragma vector always
          for (t11=lbv;t11<=ubv;t11++) {
            dI[t7][t8][t11] += (dO[t7][t8 + t9 / 3][(t9 % 3) + t11 / 64][(-63*t9+t10)] * W_RSKC[t9 / 3][t9 % 3][(-63*t9+t10)][t11 % 64]);;
          }
        }
      }
    }
  }
}
}

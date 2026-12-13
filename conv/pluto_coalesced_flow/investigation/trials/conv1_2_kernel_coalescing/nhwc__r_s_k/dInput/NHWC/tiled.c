#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv1_2 dInput, batch 32, NHWC layout, RSCK weights. */
float dO_raw[32][32][32][32];
float dO[32][34][34][32];
float W[3][3][32][32];
static float W_RSKC[3][3][32][32];
float dI[1048576];

void pad_dO_data(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            memcpy_vectorized_f32(&dO[n][h + 1][1][0], &dO_raw[n][h][0][0], 32 * 32);
}

void prepare_dinput_weights(void)
{
    /* Rotate the taps and pack contiguous input channels for the MAC. */
#if defined(__riscv_vector)
    const ptrdiff_t dst_stride = 32 * sizeof(float);
    const size_t span = 32;
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma" : "=r"(vl) : "r"(span));

    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int c = 0; c < 32; ++c)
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
            for (int k = 0; k < 32; ++k)
                for (int c = 0; c < 32; ++c)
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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=32767;t2++) {
  lbv=32*t2;
  ubv=32*t2+31;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    dI[t3] = 0;;
  }
}
for (t2=0;t2<=32767;t2++) {
  for (t5=0;t5<=3;t5++) {
    for (t6=max(0,ceild(80*t5-93,93));t6<=min(2,floord(80*t5+79,93));t6++) {
      for (t7=max(ceild(80*t5-31*t6-31,31),2*t6);t7<=min(floord(80*t5-31*t6+79,31),2*t6+2);t7++) {
        for (t8=max(80*t5,31*t6+31*t7);t8<=min(80*t5+79,31*t6+31*t7+31);t8++) {
          lbv=32*t2;
          ubv=32*t2+31;
#pragma ivdep
#pragma vector always
          for (t9=lbv;t9<=ubv;t9++) {
            dI[t9] += (dO[t9 / 32768][t6 + t9 / 1024 - 32 * (t9 / 32768)][(-2*t6+t7) + t9 / 32 - 32 * (t9 / 1024)][(-31*t6-31*t7+t8)] * W_RSKC[t6][(-2*t6+t7)][(-31*t6-31*t7+t8)][t9 % 32]);;
          }
        }
      }
    }
  }
}
}

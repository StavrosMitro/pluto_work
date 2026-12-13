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
float dI[32][32][32][32];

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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=31;t7++) {
    for (t8=0;t8<=31;t8++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t9=lbv;t9<=ubv;t9++) {
        dI[t6][t7][t8][t9] = 0;;
      }
    }
  }
}
for (t3=0;t3<=3;t3++) {
  for (t4=0;t4<=3;t4++) {
    for (t8=0;t8<=34;t8++) {
      for (t9=0;t9<=31;t9++) {
        for (t10=8*t3;t10<=8*t3+7;t10++) {
          for (t11=8*t4;t11<=8*t4+7;t11++) {
            for (t12=max(0,ceild(8*t8-93,93));t12<=min(2,floord(8*t8+7,93));t12++) {
              for (t13=max(ceild(8*t8-31*t12-31,31),2*t12);t13<=min(floord(8*t8-31*t12+7,31),2*t12+2);t13++) {
                for (t14=max(8*t8,31*t12+31*t13);t14<=min(8*t8+7,31*t12+31*t13+31);t14++) {
                  lbv=0;
                  ubv=31;
#pragma ivdep
#pragma vector always
                  for (t15=lbv;t15<=ubv;t15++) {
                    dI[t9][t10][t11][t15] += (dO[t9][t10 + t12][t11 + (-2*t12+t13)][(-31*t12-31*t13+t14)] * W_RSKC[t12][(-2*t12+t13)][(-31*t12-31*t13+t14)][t15]);;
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

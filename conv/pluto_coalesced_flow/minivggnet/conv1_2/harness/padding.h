#ifndef PLUTO_CONV1_2_PADDING_H
#define PLUTO_CONV1_2_PADDING_H

#include "../memcpy_vec.h"
#include "../memset_vec.h"

static inline void pad_input_nchw(const float input[32][32][32][32],
                                  float padded[32][32][34][34])
{
    memset_vectorized_zero_f32((float *)padded, 32 * sizeof padded[0] / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&padded[n][c][h + 1][1], input[n][c][h], 32);
}

static inline void pad_input_nhwc(const float input[32][32][32][32],
                                  float padded[32][34][34][32])
{
    memset_vectorized_zero_f32((float *)padded, 32 * sizeof padded[0] / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            memcpy_vectorized_f32(&padded[n][h + 1][1][0], &input[n][h][0][0], 32 * 32);
}

#endif

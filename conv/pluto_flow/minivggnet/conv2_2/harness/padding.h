#ifndef PLUTO_CONV2_2_PADDING_H
#define PLUTO_CONV2_2_PADDING_H

#include "../memcpy_vec.h"
#include "../memset_vec.h"
#include <string.h>

static inline void pad_input_nchw(const float input[32][64][16][16],
                                  float padded[32][64][18][18])
{
    memset_vectorized_zero_f32((float *)padded, 32 * sizeof padded[0] / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 64; ++c)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&padded[n][c][h + 1][1], input[n][c][h],
                                      sizeof input[n][c][h] / sizeof(float));
}

static inline void pad_input_nhwc(const float input[32][16][16][64],
                                  float padded[32][18][18][64])
{
    memset_vectorized_zero_f32((float *)padded, 32 * sizeof padded[0] / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            memcpy_vectorized_f32(&padded[n][h + 1][1][0], &input[n][h][0][0],
                                  sizeof input[n][h] / sizeof(float));
}

#endif

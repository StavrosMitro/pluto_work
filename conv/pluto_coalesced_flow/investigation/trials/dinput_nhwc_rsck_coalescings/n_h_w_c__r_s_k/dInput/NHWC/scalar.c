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
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w)
                for (int c = 0; c < 64; ++c)
                    dI[n][h][w][c] = 0;

    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w)
                for (int c = 0; c < 64; ++c)
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            for (int k = 0; k < 64; ++k)
                                dI[n][h][w][c] += dO[n][h + r][w + s][k]
                                           * W_rot[r][s][c][k];
#pragma endscop
}

#include "../memcpy_vec.h"
#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, coalesced spatial axes and KCRS dW. */
float I_raw[32][32][16][16];
float dO_raw[32][64][16][16];
float I[32][32][326];
float dO[32][64][288];
float dW[2048][9];

void pad_dWeights_FLAT(void)
{
    /* I has an 18 x 18 padded plane plus two trailing guard elements. */
    memset_vectorized_zero_f32(&I[0][0][0], sizeof(I) / sizeof(float));
    /* Positions 16 and 17 of each dO row stay zero. */
    memset_vectorized_zero_f32(&dO[0][0][0], sizeof(dO) / sizeof(float));
    for (int n = 0; n < 32; ++n) {
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&I[n][c][18 * (h + 1) + 1], I_raw[n][c][h],
                                      sizeof(I_raw[n][c][h]) / sizeof(float));
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][18 * h], dO_raw[n][k][h],
                                      sizeof(dO_raw[n][k][h]) / sizeof(float));
    }
}

/* v2 change 4: p = 64 * c + k (k fastest); dW keeps the KCRS memory order of v1. */
void dWeights_FLAT(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int x = 0; x < 9; ++x)
            for (int n = 0; n < 32; ++n)
                for (int t = 0; t < 288; ++t)
                    dW[(p % 64) * 32 + p / 64][x] += I[(n)][(p / 64)][(t) + 18 * (x / 3) + (x % 3)] * dO[(n)][(p % 64)][(t)];
#pragma endscop
}

#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv2_2 dInput, batch 32, NCHW layout, KCRS weights. */
float dO_raw[32][64][16][16];
float dO[32][64][18][18];
float W[64][64][3][3];
float dI[2048][16][16];

void pad_dO_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][h + 1][1], dO_raw[n][k][h], 16);
}

void dInput_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w) {
                dI[p][h][w] = 0;
                for (int k = 0; k < 64; ++k)
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            dI[p][h][w] += dO[(p / 64)][(k)][(h) + (r)][(w) + (s)] * W[(k)][(p % 64)][2 - (r)][2 - (s)];
            }
#pragma endscop
}

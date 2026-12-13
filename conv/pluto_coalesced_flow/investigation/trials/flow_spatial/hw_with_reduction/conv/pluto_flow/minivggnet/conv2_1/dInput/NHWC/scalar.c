#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv2_1 dInput, batch 32, NHWC layout, RSCK weights. */
float dO_raw[32][16][16][64];
float dO[32][18][18][64];
float W[3][3][32][64];
float dI[32][256][32];

void pad_dO_NHWC(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            memcpy_vectorized_f32(&dO[n][h + 1][1][0], &dO_raw[n][h][0][0], 16 * 64);
}

void dInput_NHWC(void)
{
#pragma scop

    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 256; ++p)
                for (int c = 0; c < 32; ++c) {
                    dI[n][p][c] = 0;
                    for (int q = 0; q < 576; ++q)
                        dI[n][p][c] += dO[n][(p / 16) + (q / 192)][(p % 16) + ((q / 64) % 3)][(q % 64)] * W[2 - (q / 192)][2 - ((q / 64) % 3)][c][(q % 64)];
                }

#pragma endscop
}

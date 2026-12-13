#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv2_2 dInput, batch 32, TileMind's padded spatial stream and KCRS weights. */
float dO_raw[32][64][16][16];
float dO[32][64][326];
float W[64][64][3][3];
float dI[32][64][288];

void pad_dO_FLAT(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][18 * (h + 1) + 1], dO_raw[n][k][h], 16);
}

void dInput_FLAT(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 64; ++c)
            for (int t = 0; t < 288; ++t) {
                dI[n][c][t] = 0;
                for (int q = 0; q < 192; ++q)
                    for (int s = 0; s < 3; ++s)
                        dI[n][c][t] += dO[(n)][(q / 3)][(t) + 18 * (q % 3) + (s)] * W[(q / 3)][(c)][2 - (q % 3)][2 - (s)];
            }
#pragma endscop
}

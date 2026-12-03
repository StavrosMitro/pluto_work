#include <string.h>

/* conv1_2 dInput, batch 32, NHWC layout, RSCK weights. */
float dO_raw[32][32][32][32];
float dO[32][34][34][32];
float W[3][3][32][32];
float dI[32][32][32][32];

void pad_dO_NHWC(void)
{
    memset(dO, 0, sizeof(dO));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            for (int w = 0; w < 32; ++w)
                for (int k = 0; k < 32; ++k)
                    dO[n][h + 1][w + 1][k] = dO_raw[n][h][w][k];
}

void dInput_NHWC(void)
{
#pragma scop

    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            for (int w = 0; w < 32; ++w)
                for (int c = 0; c < 32; ++c) {
                    dI[n][h][w][c] = 0;
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            for (int k = 0; k < 32; ++k)
                                dI[n][h][w][c] += dO[n][h + r][w + s][k] * W[2 - r][2 - s][c][k];
                }

#pragma endscop
}

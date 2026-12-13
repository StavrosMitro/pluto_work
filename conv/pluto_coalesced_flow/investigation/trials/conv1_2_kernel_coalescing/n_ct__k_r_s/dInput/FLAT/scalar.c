#include "../../memset_vec.h"
#include "../../memcpy_vec.h"

/* conv1_2 dInput, batch 32, TileMind's padded spatial stream and KCRS weights. */
float dO_raw[32][32][32][32];
float dO[32][32][1158];
float W[32][32][3][3];
float dI[32][34816];

void pad_dO_FLAT(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&dO[n][k][34 * (h + 1) + 1], dO_raw[n][k][h], 32);
}

void dInput_FLAT(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 34816; ++p) {
            dI[n][p] = 0;
            for (int k = 0; k < 32; ++k)
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s)
                        dI[n][p] += dO[(n)][(k)][(p % 1088) + 34 * (r) + (s)] * W[(k)][(p / 1088)][2 - (r)][2 - (s)];
        }
#pragma endscop
}

#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][32][9];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 32; ++k)
        for (int c = 0; c < 32; ++c)
            for (int p = 0; p < 9; ++p)
                for (int q = 0; q < 1024; ++q)
                    for (int w = 0; w < 32; ++w)
                        dW[k][c][p] += I[(q / 32)][(c)][(q % 32) + (p / 3)][(w) + (p % 3)] * dO[(q / 32)][(k)][(q % 32)][(w)];
#pragma endscop
}

#include "../memset_vec.h"

/* conv1_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][3][34][34];
float dO[32][32][32][32];
float dW[96][9];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 96; ++p)
        for (int x = 0; x < 9; ++x)
            for (int q = 0; q < 1024; ++q)
                for (int w = 0; w < 32; ++w)
                    dW[p][x] += I[(q / 32)][(p % 3)][(q % 32) + (x / 3)][(w) + (x % 3)] * dO[(q / 32)][(p / 3)][(q % 32)][(w)];
#pragma endscop
}

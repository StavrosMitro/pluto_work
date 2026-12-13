#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[1024][9];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 1024; ++p)
        for (int x = 0; x < 9; ++x)
            for (int n = 0; n < 32; ++n)
                for (int q = 0; q < 1024; ++q)
                    dW[p][x] += I[(n)][(p % 32)][(q / 32) + (x / 3)][(q % 32) + (x % 3)] * dO[(n)][(p / 32)][(q / 32)][(q % 32)];
#pragma endscop
}

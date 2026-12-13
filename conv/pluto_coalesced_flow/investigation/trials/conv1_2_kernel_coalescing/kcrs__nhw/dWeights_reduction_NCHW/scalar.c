#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[9216];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 9216; ++p)
        for (int q = 0; q < 32768; ++q)
            dW[p] += I[(q / 1024)][(p / 9 % 32)][(q / 32 % 32) + (p / 3 % 3)][(q % 32) + (p % 3)] * dO[(q / 1024)][(p / 288)][(q / 32 % 32)][(q % 32)];
#pragma endscop
}

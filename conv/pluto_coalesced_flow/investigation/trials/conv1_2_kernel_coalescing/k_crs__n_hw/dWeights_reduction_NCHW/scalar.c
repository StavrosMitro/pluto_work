#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][288];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 32; ++k)
        for (int p = 0; p < 288; ++p)
            for (int n = 0; n < 32; ++n)
                for (int q = 0; q < 1024; ++q)
                    dW[k][p] += I[(n)][(p / 9)][(q / 32) + (p / 3 % 3)][(q % 32) + (p % 3)] * dO[(n)][(k)][(q / 32)][(q % 32)];
#pragma endscop
}

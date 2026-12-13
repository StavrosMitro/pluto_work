#include "../memset_vec.h"

/* conv1_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][3][34][34];
float dO[32][32][32][32];
float dW[864];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 864; ++p)
        for (int n = 0; n < 32; ++n)
            for (int h = 0; h < 32; ++h)
                for (int w = 0; w < 32; ++w)
                    dW[p] += I[(n)][(p / 9 % 3)][(h) + (p / 3 % 3)][(w) + (p % 3)] * dO[(n)][(p / 27)][(h)][(w)];
#pragma endscop
}

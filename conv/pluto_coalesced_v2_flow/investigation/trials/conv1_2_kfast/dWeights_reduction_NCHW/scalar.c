#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[3072][3];

/* v2 change 4: p = 32 * (3 * c + r) + k (k fastest); dW keeps the KCRS memory order of v1. */
void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 3072; ++p)
        for (int s = 0; s < 3; ++s)
            for (int n = 0; n < 32; ++n)
                for (int h = 0; h < 32; ++h)
                    for (int w = 0; w < 32; ++w)
                        dW[3 * ((p % 32) * 32 + p / 96) + p / 32 % 3][s] += I[(n)][(p / 96)][(h) + (p / 32 % 3)][(w) + (s)] * dO[(n)][(p % 32)][(h)][(w)];
#pragma endscop
}

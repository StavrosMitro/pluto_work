#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[2048][9];

/* v2 change 4: p = 64 * c + k (k fastest); dW keeps the KCRS memory order of v1. */
void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int x = 0; x < 9; ++x)
            for (int n = 0; n < 32; ++n)
                for (int h = 0; h < 16; ++h)
                    for (int w = 0; w < 16; ++w)
                        dW[(p % 64) * 32 + p / 64][x] += I[(n)][(p / 64)][(h) + (x / 3)][(w) + (x % 3)] * dO[(n)][(p % 64)][(h)][(w)];
#pragma endscop
}

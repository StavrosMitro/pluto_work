#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[64][32][9];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int c = 0; c < 32; ++c)
            for (int p = 0; p < 9; ++p)
                for (int n = 0; n < 32; ++n)
                    for (int h = 0; h < 16; ++h)
                        for (int w = 0; w < 16; ++w)
                            dW[k][c][p] += I[(n)][(c)][(h) + (p / 3)][(w) + (p % 3)] * dO[(n)][(k)][(h)][(w)];
#pragma endscop
}

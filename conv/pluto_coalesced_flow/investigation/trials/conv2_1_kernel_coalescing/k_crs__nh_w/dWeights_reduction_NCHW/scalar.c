#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[64][288];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int p = 0; p < 288; ++p)
            for (int q = 0; q < 512; ++q)
                for (int w = 0; w < 16; ++w)
                    dW[k][p] += I[(q / 16)][(p / 9)][(q % 16) + (p / 3 % 3)][(w) + (p % 3)] * dO[(q / 16)][(k)][(q % 16)][(w)];
#pragma endscop
}

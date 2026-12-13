#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[18432];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 18432; ++p)
        for (int n = 0; n < 32; ++n)
            for (int q = 0; q < 256; ++q)
                dW[p] += I[(n)][(p / 9 % 32)][(q / 16) + (p / 3 % 3)][(q % 16) + (p % 3)] * dO[(n)][(p / 288)][(q / 16)][(q % 16)];
#pragma endscop
}

#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[4096][9];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 4096; ++p)
        for (int x = 0; x < 9; ++x)
            for (int q = 0; q < 512; ++q)
                for (int w = 0; w < 16; ++w)
                    dW[p][x] += I[(q / 16)][(p % 64)][(q % 16) + (x / 3)][(w) + (x % 3)] * dO[(q / 16)][(p / 64)][(q % 16)][(w)];
#pragma endscop
}

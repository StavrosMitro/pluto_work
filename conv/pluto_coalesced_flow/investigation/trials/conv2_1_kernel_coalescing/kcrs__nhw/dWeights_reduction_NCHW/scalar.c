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
        for (int q = 0; q < 8192; ++q)
            dW[p] += I[(q / 256)][(p / 9 % 32)][(q / 16 % 16) + (p / 3 % 3)][(q % 16) + (p % 3)] * dO[(q / 256)][(p / 288)][(q / 16 % 16)][(q % 16)];
#pragma endscop
}

#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[2048][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int n = 0; n < 32; ++n)
                    for (int q = 0; q < 256; ++q)
                        dW[p][r][s] += I[(n)][(p % 32)][(q / 16) + (r)][(q % 16) + (s)] * dO[(n)][(p / 32)][(q / 16)][(q % 16)];
#pragma endscop
}

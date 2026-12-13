#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[64][32][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int c = 0; c < 32; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    for (int q = 0; q < 512; ++q)
                        for (int w = 0; w < 16; ++w)
                            dW[k][c][r][s] += I[(q / 16)][(c)][(q % 16) + (r)][(w) + (s)] * dO[(q / 16)][(k)][(q % 16)][(w)];
#pragma endscop
}

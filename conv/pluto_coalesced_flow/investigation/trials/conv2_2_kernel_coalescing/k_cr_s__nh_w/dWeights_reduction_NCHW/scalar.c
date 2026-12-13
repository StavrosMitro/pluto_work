#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][192][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int p = 0; p < 192; ++p)
            for (int s = 0; s < 3; ++s)
                for (int q = 0; q < 512; ++q)
                    for (int w = 0; w < 16; ++w)
                        dW[k][p][s] += I[(q / 16)][(p / 3)][(q % 16) + (p % 3)][(w) + (s)] * dO[(q / 16)][(k)][(q % 16)][(w)];
#pragma endscop
}

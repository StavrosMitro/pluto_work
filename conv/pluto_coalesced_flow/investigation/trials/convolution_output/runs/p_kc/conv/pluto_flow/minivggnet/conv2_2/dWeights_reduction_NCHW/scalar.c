#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[4096][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0], sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 4096; ++p)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    for (int q = 0; q < 8192; ++q)
                        dW[p][r][s] += I[(q / 256)][(p % 64)][((q / 16) % 16) + r][(q % 16) + s] * dO[(q / 256)][(p / 64)][((q / 16) % 16)][(q % 16)];
#pragma endscop
}

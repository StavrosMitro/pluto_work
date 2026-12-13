#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][576];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0], sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int p = 0; p < 576; ++p)
                    for (int q = 0; q < 8192; ++q)
                        dW[k][p] += I[(q / 256)][(p / 9)][((q / 16) % 16) + ((p / 3) % 3)][(q % 16) + (p % 3)] * dO[(q / 256)][k][((q / 16) % 16)][(q % 16)];
#pragma endscop
}

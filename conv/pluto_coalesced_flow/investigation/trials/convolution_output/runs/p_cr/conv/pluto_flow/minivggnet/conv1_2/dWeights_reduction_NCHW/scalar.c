#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][96][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0], sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 32; ++k)
        for (int p = 0; p < 96; ++p)
                for (int s = 0; s < 3; ++s)
                    for (int q = 0; q < 32768; ++q)
                        dW[k][p][s] += I[(q / 1024)][(p / 3)][((q / 32) % 32) + (p % 3)][(q % 32) + s] * dO[(q / 1024)][k][((q / 32) % 32)][(q % 32)];
#pragma endscop
}

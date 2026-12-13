#include "../memset_vec.h"

/* conv1_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][34][34];
float dO[32][32][32][32];
float dW[32][32][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 32; ++k)
        for (int c = 0; c < 32; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    for (int n = 0; n < 32; ++n)
                        for (int q = 0; q < 1024; ++q)
                            dW[k][c][r][s] += I[(n)][(c)][(q / 32) + (r)][(q % 32) + (s)] * dO[(n)][(k)][(q / 32)][(q % 32)];
#pragma endscop
}

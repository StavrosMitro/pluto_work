#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][64][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int c = 0; c < 64; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    for (int n = 0; n < 32; ++n)
                        for (int h = 0; h < 16; ++h)
                            for (int w = 0; w < 16; ++w)
                                dW[k][c][r][s] += I[(n)][(c)][(h) + (r)][(w) + (s)] * dO[(n)][(k)][(h)][(w)];
#pragma endscop
}

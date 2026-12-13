#include "../memset_vec.h"

/* conv2_2 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][64][18][18];
float dO[32][64][16][16];
float dW[4096][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 4096; ++p)
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int n = 0; n < 32; ++n)
                    for (int h = 0; h < 16; ++h)
                        for (int w = 0; w < 16; ++w)
                            dW[p][r][s] += I[(n)][(p % 64)][(h) + (r)][(w) + (s)] * dO[(n)][(p / 64)][(h)][(w)];
#pragma endscop
}

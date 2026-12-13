#include "../memset_vec.h"

/* conv2_1 dWeights, batch 32, pre-padded NCHW input and KCRS dW. */
float I[32][32][18][18];
float dO[32][64][16][16];
float dW[6144][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));

#pragma scop
    for (int p = 0; p < 6144; ++p)
        for (int s = 0; s < 3; ++s)
            for (int n = 0; n < 32; ++n)
                for (int h = 0; h < 16; ++h)
                    for (int w = 0; w < 16; ++w)
                        dW[p][s] += I[(n)][(p / 3 % 32)][(h) + (p % 3)][(w) + (s)] * dO[(n)][(p / 96)][(h)][(w)];
#pragma endscop
}

/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[1024][3][3];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 1024; ++p)
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s) {
                dW[p][r][s] = 0;
                for (int n = 0; n < 32; ++n)
                    for (int h = 0; h < 32; ++h)
                        for (int w = 0; w < 32; ++w)
                            dW[p][r][s] += I[(n)][(p % 32)][(h) + (r)][(w) + (s)] * dO[(n)][(p / 32)][(h)][(w)];
            }
#pragma endscop
}
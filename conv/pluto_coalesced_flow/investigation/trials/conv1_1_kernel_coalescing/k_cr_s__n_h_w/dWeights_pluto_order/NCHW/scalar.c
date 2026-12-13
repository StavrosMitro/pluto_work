/* conv1_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][3][34][34];
float dW[32][9][3];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int k = 0; k < 32; ++k)
        for (int p = 0; p < 9; ++p)
            for (int s = 0; s < 3; ++s) {
                dW[k][p][s] = 0;
                for (int n = 0; n < 32; ++n)
                    for (int h = 0; h < 32; ++h)
                        for (int w = 0; w < 32; ++w)
                            dW[k][p][s] += I[(n)][(p / 3)][(h) + (p % 3)][(w) + (s)] * dO[(n)][(k)][(h)][(w)];
            }
#pragma endscop
}
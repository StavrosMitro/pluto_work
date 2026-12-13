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
                for (int q = 0; q < 1024; ++q)
                    for (int w = 0; w < 32; ++w)
                        dW[p][r][s] += I[(q / 32)][(p % 32)][(q % 32) + (r)][(w) + (s)] * dO[(q / 32)][(p / 32)][(q % 32)][(w)];
            }
#pragma endscop
}
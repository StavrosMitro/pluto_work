/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[9216];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 9216; ++p) {
        dW[p] = 0;
        for (int q = 0; q < 1024; ++q)
            for (int w = 0; w < 32; ++w)
                dW[p] += I[(q / 32)][(p / 9 % 32)][(q % 32) + (p / 3 % 3)][(w) + (p % 3)] * dO[(q / 32)][(p / 288)][(q % 32)][(w)];
    }
#pragma endscop
}
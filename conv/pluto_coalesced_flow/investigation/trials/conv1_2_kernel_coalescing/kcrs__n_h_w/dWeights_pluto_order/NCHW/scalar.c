/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[9216];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 9216; ++p) {
        dW[p] = 0;
        for (int n = 0; n < 32; ++n)
            for (int h = 0; h < 32; ++h)
                for (int w = 0; w < 32; ++w)
                    dW[p] += I[(n)][(p / 9 % 32)][(h) + (p / 3 % 3)][(w) + (p % 3)] * dO[(n)][(p / 288)][(h)][(w)];
    }
#pragma endscop
}
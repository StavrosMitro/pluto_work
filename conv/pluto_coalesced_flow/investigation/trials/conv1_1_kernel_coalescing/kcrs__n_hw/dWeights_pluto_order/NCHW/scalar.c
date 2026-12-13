/* conv1_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][3][34][34];
float dW[864];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 864; ++p) {
        dW[p] = 0;
        for (int n = 0; n < 32; ++n)
            for (int q = 0; q < 1024; ++q)
                dW[p] += I[(n)][(p / 9 % 3)][(q / 32) + (p / 3 % 3)][(q % 32) + (p % 3)] * dO[(n)][(p / 27)][(q / 32)][(q % 32)];
    }
#pragma endscop
}
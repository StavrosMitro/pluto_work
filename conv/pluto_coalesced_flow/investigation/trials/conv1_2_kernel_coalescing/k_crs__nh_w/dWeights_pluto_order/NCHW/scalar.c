/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][288];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int k = 0; k < 32; ++k)
        for (int p = 0; p < 288; ++p) {
            dW[k][p] = 0;
            for (int q = 0; q < 1024; ++q)
                for (int w = 0; w < 32; ++w)
                    dW[k][p] += I[(q / 32)][(p / 9)][(q % 32) + (p / 3 % 3)][(w) + (p % 3)] * dO[(q / 32)][(k)][(q % 32)][(w)];
        }
#pragma endscop
}
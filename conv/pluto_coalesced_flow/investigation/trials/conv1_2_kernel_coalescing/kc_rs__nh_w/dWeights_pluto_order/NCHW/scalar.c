/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[1024][9];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 1024; ++p)
        for (int x = 0; x < 9; ++x) {
            dW[p][x] = 0;
            for (int q = 0; q < 1024; ++q)
                for (int w = 0; w < 32; ++w)
                    dW[p][x] += I[(q / 32)][(p % 32)][(q % 32) + (x / 3)][(w) + (x % 3)] * dO[(q / 32)][(p / 32)][(q % 32)][(w)];
        }
#pragma endscop
}
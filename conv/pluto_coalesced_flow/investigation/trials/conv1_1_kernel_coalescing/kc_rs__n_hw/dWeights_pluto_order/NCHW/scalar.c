/* conv1_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][3][34][34];
float dW[96][9];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 96; ++p)
        for (int x = 0; x < 9; ++x) {
            dW[p][x] = 0;
            for (int n = 0; n < 32; ++n)
                for (int q = 0; q < 1024; ++q)
                    dW[p][x] += I[(n)][(p % 3)][(q / 32) + (x / 3)][(q % 32) + (x % 3)] * dO[(n)][(p / 3)][(q / 32)][(q % 32)];
        }
#pragma endscop
}
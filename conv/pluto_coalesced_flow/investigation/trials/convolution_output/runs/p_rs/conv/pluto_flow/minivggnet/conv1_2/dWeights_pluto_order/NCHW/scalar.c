/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][32][9];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop

    for (int k = 0; k < 32; ++k)
        for (int c = 0; c < 32; ++c)
            for (int p = 0; p < 9; ++p) {
                    dW[k][c][p] = 0;
                    for (int q = 0; q < 32768; ++q)
                        dW[k][c][p] += I[(q / 1024)][c][((q / 32) % 32) + (p / 3)][(q % 32) + (p % 3)] * dO[(q / 1024)][k][((q / 32) % 32)][(q % 32)];
                }

#pragma endscop
}
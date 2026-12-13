float dI[32][512], dO[32][100], WT[100][512];

float W[512][100];

void prepare_weights(void)
{
    for (int c = 0; c < 512; ++c)
        for (int k = 0; k < 100; ++k)
            WT[k][c] = W[c][k];
}

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 16384; ++q)
        dI[(q / 512)][(q % 512)] = 0.0f;
    for (int q = 0; q < 16384; ++q)
        for (int k = 0; k < 100; ++k)
            dI[(q / 512)][(q % 512)] += dO[(q / 512)][k] * WT[k][(q % 512)];
#pragma endscop
}

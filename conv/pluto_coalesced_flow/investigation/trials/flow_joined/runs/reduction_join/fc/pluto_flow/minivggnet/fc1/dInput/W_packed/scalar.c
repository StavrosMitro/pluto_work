float dI[32][4096], dO[32][512], WT[512][4096];

float W[4096][512];

void prepare_weights(void)
{
    for (int c = 0; c < 4096; ++c)
        for (int k = 0; k < 512; ++k)
            WT[k][c] = W[c][k];
}

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 131072; ++q)
        dI[(q / 4096)][(q % 4096)] = 0.0f;
    for (int q = 0; q < 131072; ++q)
        for (int k = 0; k < 512; ++k)
            dI[(q / 4096)][(q % 4096)] += dO[(q / 4096)][k] * WT[k][(q % 4096)];
#pragma endscop
}

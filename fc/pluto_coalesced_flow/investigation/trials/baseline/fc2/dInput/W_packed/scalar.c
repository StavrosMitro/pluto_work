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
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 512; ++c)
            dI[n][c] = 0.0f;
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 100; ++k)
            for (int c = 0; c < 512; ++c)
                dI[n][c] += dO[n][k] * WT[k][c];
#pragma endscop
}

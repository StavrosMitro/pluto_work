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
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 4096; ++c)
            dI[n][c] = 0.0f;
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 512; ++k)
            for (int c = 0; c < 4096; ++c)
                dI[n][c] += dO[n][k] * WT[k][c];
#pragma endscop
}

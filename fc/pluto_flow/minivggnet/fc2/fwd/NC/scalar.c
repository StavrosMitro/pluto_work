float I[32][512], W[512][100], O[32][100], bias[100];

void kernel(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 100; ++k)
            O[n][k] = bias[k];
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 512; ++c)
            for (int k = 0; k < 100; ++k)
                O[n][k] += I[n][c] * W[c][k];
#pragma endscop
}

float I[32][4096], W[4096][512], O[32][512], bias[512];

void kernel(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 512; ++k)
            O[n][k] = bias[k];
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 4096; ++c)
            for (int k = 0; k < 512; ++k)
                O[n][k] += I[n][c] * W[c][k];
#pragma endscop
}

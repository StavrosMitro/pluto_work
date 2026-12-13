float dI[32][4096], dO[32][512], W[4096][512];

void kernel(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 4096; ++c)
            dI[n][c] = 0.0f;
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 512; ++k)
            for (int c = 0; c < 4096; ++c)
                dI[n][c] += dO[n][k] * W[c][k];
#pragma endscop
}

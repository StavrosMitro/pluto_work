float dI_T[4096][32], dO_T[512][32], W[4096][512];

void kernel(void)
{
#pragma scop
    for (int c = 0; c < 4096; ++c)
        for (int n = 0; n < 32; ++n)
            dI_T[c][n] = 0.0f;

    for (int c = 0; c < 4096; ++c)
        for (int k = 0; k < 512; ++k)
            for (int n = 0; n < 32; ++n)
                dI_T[c][n] += W[c][k] * dO_T[k][n];
#pragma endscop
}

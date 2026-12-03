float dI_T[512][32], dO_T[100][32], W[512][100];

void kernel(void)
{
#pragma scop
    for (int c = 0; c < 512; ++c)
        for (int n = 0; n < 32; ++n)
            dI_T[c][n] = 0.0f;

    for (int c = 0; c < 512; ++c)
        for (int k = 0; k < 100; ++k)
            for (int n = 0; n < 32; ++n)
                dI_T[c][n] += W[c][k] * dO_T[k][n];
#pragma endscop
}

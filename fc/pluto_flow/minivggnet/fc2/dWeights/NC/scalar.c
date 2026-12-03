float I[32][512], dO[32][100], dW[512][100];

void kernel(void)
{
#pragma scop
    for (int c = 0; c < 512; ++c)
        for (int k = 0; k < 100; ++k)
            dW[c][k] = 0.0f;
    for (int c = 0; c < 512; ++c)
        for (int n = 0; n < 32; ++n)
            for (int k = 0; k < 100; ++k)
                dW[c][k] += I[n][c] * dO[n][k];
#pragma endscop
}

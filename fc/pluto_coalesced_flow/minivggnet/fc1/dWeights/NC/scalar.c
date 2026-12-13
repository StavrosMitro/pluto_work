float I[32][4096], dO[32][512], dW[4096][512];

void kernel(void)
{
#pragma scop
    for (int c = 0; c < 4096; ++c)
        for (int k = 0; k < 512; ++k)
            dW[c][k] = 0.0f;
    for (int c = 0; c < 4096; ++c)
        for (int n = 0; n < 32; ++n)
            for (int k = 0; k < 512; ++k)
                dW[c][k] += I[n][c] * dO[n][k];
#pragma endscop
}

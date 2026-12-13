float dI[16384], dO[32][100], W[512][100];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 16384; ++q)
        dI[q] = 0.0f;
    for (int q = 0; q < 16384; ++q)
        for (int k = 0; k < 100; ++k)
            dI[q] += dO[(q / 512)][k] * W[(q % 512)][k];
#pragma endscop
}

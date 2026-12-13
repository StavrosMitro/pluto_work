float dI[32][4096], dO[32][512], W[4096][512];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 131072; ++q)
        dI[(q / 4096)][(q % 4096)] = 0.0f;
    for (int q = 0; q < 131072; ++q)
        for (int k = 0; k < 512; ++k)
            dI[(q / 4096)][(q % 4096)] += dO[(q / 4096)][k] * W[(q % 4096)][k];
#pragma endscop
}

float dI_T[512][32], dO_T[100][32], W[512][100];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 16384; ++q)
        dI_T[(q / 32)][(q % 32)] = 0.0f;

    for (int q = 0; q < 16384; ++q)
        for (int k = 0; k < 100; ++k)
            dI_T[(q / 32)][(q % 32)] += W[(q / 32)][k] * dO_T[k][(q % 32)];
#pragma endscop
}

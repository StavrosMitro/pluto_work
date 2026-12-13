float dI_T[4096][32], dO_T[512][32], W[4096][512];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 131072; ++q)
        dI_T[(q / 32)][(q % 32)] = 0.0f;

    for (int q = 0; q < 131072; ++q)
        for (int k = 0; k < 512; ++k)
            dI_T[(q / 32)][(q % 32)] += W[(q / 32)][k] * dO_T[k][(q % 32)];
#pragma endscop
}

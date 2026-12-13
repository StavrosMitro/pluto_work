float I[32][4096], W[4096][512], O[16384], bias[512];
float R[16384];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 16384; ++q)
        O[q] = bias[(q % 512)];
    for (int q = 0; q < 16384; ++q)
        for (int c = 0; c < 4096; ++c)
            O[q] += I[(q / 512)][c] * W[c][(q % 512)];
    for (int q = 0; q < 16384; ++q)
        R[q] = O[q] > 0.0f ? O[q] : 0.0f;
#pragma endscop
}

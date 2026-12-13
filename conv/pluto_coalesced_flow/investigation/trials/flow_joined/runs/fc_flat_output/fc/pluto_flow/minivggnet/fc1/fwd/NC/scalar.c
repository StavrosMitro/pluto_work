float I[32][4096], W[4096][512], O[16384], bias[512];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 16384; ++q)
        O[q] = bias[(q % 512)];
    for (int q = 0; q < 16384; ++q)
        for (int c = 0; c < 4096; ++c)
            O[q] += I[(q / 512)][c] * W[c][(q % 512)];
#pragma endscop
}

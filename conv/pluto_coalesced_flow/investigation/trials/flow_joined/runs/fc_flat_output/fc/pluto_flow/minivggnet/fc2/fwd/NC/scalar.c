float I[32][512], W[512][100], O[3200], bias[100];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 3200; ++q)
        O[q] = bias[(q % 100)];
    for (int q = 0; q < 3200; ++q)
        for (int c = 0; c < 512; ++c)
            O[q] += I[(q / 100)][c] * W[c][(q % 100)];
#pragma endscop
}

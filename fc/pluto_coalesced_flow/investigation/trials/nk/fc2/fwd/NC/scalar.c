float I[32][512], W[512][100], O[32][100], bias[100];

void kernel(void)
{
#pragma scop
    for (int p = 0; p < 3200; ++p)
            O[p / 100][p % 100] = bias[p % 100];
    for (int p = 0; p < 3200; ++p)
        for (int c = 0; c < 512; ++c)
                O[p / 100][p % 100] += I[p / 100][c] * W[c][p % 100];
#pragma endscop
}

float I[32][4096], W[4096][512], O[32][512], bias[512];
float R[32][512];

void kernel(void)
{
#pragma scop
    for (int p = 0; p < 16384; ++p)
            O[p / 512][p % 512] = bias[p % 512];
    for (int p = 0; p < 16384; ++p)
        for (int c = 0; c < 4096; ++c)
                O[p / 512][p % 512] += I[p / 512][c] * W[c][p % 512];
    for (int p = 0; p < 16384; ++p)
            R[p / 512][p % 512] = O[p / 512][p % 512] > 0.0f ? O[p / 512][p % 512] : 0.0f;
#pragma endscop
}

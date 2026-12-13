float I[32][4096], W[4096][512], O[32][512], bias[512];
float R[32][512];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 16384; ++q)
        O[(q / 512)][(q % 512)] = bias[(q % 512)];
    for (int q = 0; q < 16384; ++q)
        for (int c = 0; c < 4096; ++c)
            O[(q / 512)][(q % 512)] += I[(q / 512)][c] * W[c][(q % 512)];
    for (int q = 0; q < 16384; ++q)
        R[(q / 512)][(q % 512)] = O[(q / 512)][(q % 512)] > 0.0f ? O[(q / 512)][(q % 512)] : 0.0f;
#pragma endscop
}

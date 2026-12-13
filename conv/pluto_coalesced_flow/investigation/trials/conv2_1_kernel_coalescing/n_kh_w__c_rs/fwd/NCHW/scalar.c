/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float W[64][32][3][3];
float bias[64];
float O[32][1024][16];

void fwd_NCHW(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 1024; ++p)
            for (int w = 0; w < 16; ++w) {
                O[n][p][w] = bias[(p / 16)];
                for (int c = 0; c < 32; ++c)
                    for (int q = 0; q < 9; ++q)
                        O[n][p][w] += I[(n)][(c)][(p % 16) + (q / 3)][(w) + (q % 3)] * W[(p / 16)][(c)][(q / 3)][(q % 3)];
            }
#pragma endscop
}
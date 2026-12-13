/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[1024][32][32];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 1024; ++p)
        for (int h = 0; h < 32; ++h)
            for (int w = 0; w < 32; ++w) {
                O[p][h][w] = bias[(p % 32)];
                for (int c = 0; c < 32; ++c)
                    for (int q = 0; q < 9; ++q)
                        O[p][h][w] += I[(p / 32)][(c)][(h) + (q / 3)][(w) + (q % 3)] * W[(p % 32)][(c)][(q / 3)][(q % 3)];
            }
#pragma endscop
}
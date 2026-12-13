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
                for (int q = 0; q < 96; ++q)
                    for (int s = 0; s < 3; ++s)
                        O[p][h][w] += I[(p / 32)][(q / 3)][(h) + (q % 3)][(w) + (s)] * W[(p % 32)][(q / 3)][(q % 3)][(s)];
            }
#pragma endscop
}
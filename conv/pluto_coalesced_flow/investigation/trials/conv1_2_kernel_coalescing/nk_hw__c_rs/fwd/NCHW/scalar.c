/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[1024][1024];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 1024; ++p)
        for (int x = 0; x < 1024; ++x) {
            O[p][x] = bias[(p % 32)];
            for (int c = 0; c < 32; ++c)
                for (int q = 0; q < 9; ++q)
                    O[p][x] += I[(p / 32)][(c)][(x / 32) + (q / 3)][(x % 32) + (q % 3)] * W[(p % 32)][(c)][(q / 3)][(q % 3)];
        }
#pragma endscop
}
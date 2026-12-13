/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[32][32][1024];

void fwd_NCHW(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int p = 0; p < 1024; ++p) {
                O[n][k][p] = bias[(k)];
                for (int c = 0; c < 32; ++c)
                    for (int q = 0; q < 9; ++q)
                        O[n][k][p] += I[(n)][(c)][(p / 32) + (q / 3)][(p % 32) + (q % 3)] * W[(k)][(c)][(q / 3)][(q % 3)];
            }
#pragma endscop
}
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
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            O[n][k][p] += I[(n)][(c)][(p / 32) + (r)][(p % 32) + (s)] * W[(k)][(c)][(r)][(s)];
            }
#pragma endscop
}
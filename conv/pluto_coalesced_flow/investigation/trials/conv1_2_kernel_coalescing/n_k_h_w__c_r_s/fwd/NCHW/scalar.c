/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[32][32][32][32];

void fwd_NCHW(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                for (int w = 0; w < 32; ++w) {
                    O[n][k][h][w] = bias[(k)];
                    for (int c = 0; c < 32; ++c)
                        for (int r = 0; r < 3; ++r)
                            for (int s = 0; s < 3; ++s)
                                O[n][k][h][w] += I[(n)][(c)][(h) + (r)][(w) + (s)] * W[(k)][(c)][(r)][(s)];
                }
#pragma endscop
}
/* conv2_1, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][326];
float W[64][32][3][3];
float bias[64];
float O[32][64][288];

void fwd_FLAT(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int t = 0; t < 288; ++t) {
                O[n][k][t] = bias[(k)];
                for (int c = 0; c < 32; ++c)
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            O[n][k][t] += I[(n)][(c)][(t) + 18 * (r) + (s)] * W[(k)][(c)][(r)][(s)];
            }
#pragma endscop
}

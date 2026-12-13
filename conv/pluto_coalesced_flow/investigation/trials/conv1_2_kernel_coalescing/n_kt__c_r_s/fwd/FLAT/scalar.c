/* conv1_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][1158];
float W[32][32][3][3];
float bias[32];
float O[32][34816];

void fwd_FLAT(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 34816; ++p) {
            O[n][p] = bias[(p / 1088)];
            for (int c = 0; c < 32; ++c)
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s)
                        O[n][p] += I[(n)][(c)][(p % 1088) + 34 * (r) + (s)] * W[(p / 1088)][(c)][(r)][(s)];
        }
#pragma endscop
}

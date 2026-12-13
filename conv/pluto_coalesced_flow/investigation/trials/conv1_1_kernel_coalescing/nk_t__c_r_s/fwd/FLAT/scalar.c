/* conv1_1, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][3][1158];
float W[32][3][3][3];
float bias[32];
float O[1024][1088];

void fwd_FLAT(void)
{
#pragma scop
    for (int p = 0; p < 1024; ++p)
        for (int t = 0; t < 1088; ++t) {
            O[p][t] = bias[(p % 32)];
            for (int c = 0; c < 3; ++c)
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s)
                        O[p][t] += I[(p / 32)][(c)][(t) + 34 * (r) + (s)] * W[(p % 32)][(c)][(r)][(s)];
        }
#pragma endscop
}

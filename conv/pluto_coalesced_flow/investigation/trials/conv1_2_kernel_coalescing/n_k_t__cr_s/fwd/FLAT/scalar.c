/* conv1_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][1158];
float W[32][32][3][3];
float bias[32];
float O[32][32][1088];

void fwd_FLAT(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int t = 0; t < 1088; ++t) {
                O[n][k][t] = bias[(k)];
                for (int q = 0; q < 96; ++q)
                    for (int s = 0; s < 3; ++s)
                        O[n][k][t] += I[(n)][(q / 3)][(t) + 34 * (q % 3) + (s)] * W[(k)][(q / 3)][(q % 3)][(s)];
            }
#pragma endscop
}

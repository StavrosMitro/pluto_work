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
                for (int q = 0; q < 9; ++q)
                    O[n][p] += I[(n)][(c)][(p % 1088) + 34 * (q / 3) + (q % 3)] * W[(p / 1088)][(c)][(q / 3)][(q % 3)];
        }
#pragma endscop
}

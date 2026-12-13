/* conv2_1, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][326];
float W[64][32][3][3];
float bias[64];
float O[2048][288];

void fwd_FLAT(void)
{
#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int t = 0; t < 288; ++t) {
            O[p][t] = bias[(p % 64)];
            for (int c = 0; c < 32; ++c)
                for (int q = 0; q < 9; ++q)
                    O[p][t] += I[(p / 64)][(c)][(t) + 18 * (q / 3) + (q % 3)] * W[(p % 64)][(c)][(q / 3)][(q % 3)];
        }
#pragma endscop
}

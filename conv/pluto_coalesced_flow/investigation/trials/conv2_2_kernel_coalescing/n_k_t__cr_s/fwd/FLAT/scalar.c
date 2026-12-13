/* conv2_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][64][288];

void fwd_FLAT(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int t = 0; t < 288; ++t) {
                O[n][k][t] = bias[(k)];
                for (int q = 0; q < 192; ++q)
                    for (int s = 0; s < 3; ++s)
                        O[n][k][t] += I[(n)][(q / 3)][(t) + 18 * (q % 3) + (s)] * W[(k)][(q / 3)][(q % 3)][(s)];
            }
#pragma endscop
}

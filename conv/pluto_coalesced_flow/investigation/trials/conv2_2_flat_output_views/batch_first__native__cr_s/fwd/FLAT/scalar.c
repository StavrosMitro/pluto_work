/* conv2_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][64][288];

void fwd_FLAT(void)
{
#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int t = 0; t < 288; ++t) {
            O[p / 64][p % 64][t] = bias[(p % 64)];
            for (int q = 0; q < 192; ++q)
                for (int s = 0; s < 3; ++s)
                    O[p / 64][p % 64][t] += I[(p / 64)][(q / 3)][(t) + 18 * (q % 3) + (s)] * W[(p % 64)][(q / 3)][(q % 3)][(s)];
        }
#pragma endscop
}

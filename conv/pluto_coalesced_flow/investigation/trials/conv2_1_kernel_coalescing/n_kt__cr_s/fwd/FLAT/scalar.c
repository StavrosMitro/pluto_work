/* conv2_1, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][326];
float W[64][32][3][3];
float bias[64];
float O[32][18432];

void fwd_FLAT(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 18432; ++p) {
            O[n][p] = bias[(p / 288)];
            for (int q = 0; q < 96; ++q)
                for (int s = 0; s < 3; ++s)
                    O[n][p] += I[(n)][(q / 3)][(p % 288) + 18 * (q % 3) + (s)] * W[(p / 288)][(q / 3)][(q % 3)][(s)];
        }
#pragma endscop
}

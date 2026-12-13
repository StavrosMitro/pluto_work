/* conv2_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][18432];

void fwd_FLAT(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 18432; ++p) {
                O[n][p] = bias[(p / 288)];
                for (int q = 0; q < 576; ++q)
                    O[n][p] += I[n][(q / 9)][(p % 288) + 18 * ((q / 3) % 3) + (q % 3)] * W[(p / 288)][(q / 9)][((q / 3) % 3)][(q % 3)];
            }
#pragma endscop
}

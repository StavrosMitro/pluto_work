/* conv2_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[2048][288];

void fwd_FLAT(void)
{
#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int t = 0; t < 288; ++t) {
            O[64 * (p % 32) + p / 32][t] = bias[(p / 32)];
            for (int q = 0; q < 192; ++q)
                for (int s = 0; s < 3; ++s)
                    O[64 * (p % 32) + p / 32][t] += I[(p % 32)][(q / 3)][(t) + 18 * (q % 3) + (s)] * W[(p / 32)][(q / 3)][(q % 3)][(s)];
        }
#pragma endscop
}

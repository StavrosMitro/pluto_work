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
            for (int c = 0; c < 64; ++c)
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s)
                        O[64 * (p % 32) + p / 32][t] += I[(p % 32)][(c)][(t) + 18 * (r) + (s)] * W[(p / 32)][(c)][(r)][(s)];
        }
#pragma endscop
}

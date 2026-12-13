/* conv2_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[589824];

void fwd_FLAT(void)
{
#pragma scop
    for (int p = 0; p < 589824; ++p) {
        O[p] = bias[(p / 288 % 64)];
        for (int c = 0; c < 64; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    O[p] += I[(p / 18432)][(c)][(p % 288) + 18 * (r) + (s)] * W[(p / 288 % 64)][(c)][(r)][(s)];
    }
#pragma endscop
}

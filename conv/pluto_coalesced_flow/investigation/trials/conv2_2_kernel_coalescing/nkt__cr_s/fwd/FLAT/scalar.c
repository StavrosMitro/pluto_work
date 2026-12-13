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
        for (int q = 0; q < 192; ++q)
            for (int s = 0; s < 3; ++s)
                O[p] += I[(p / 18432)][(q / 3)][(p % 288) + 18 * (q % 3) + (s)] * W[(p / 288 % 64)][(q / 3)][(q % 3)][(s)];
    }
#pragma endscop
}

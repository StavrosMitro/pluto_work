/* conv1_2, batch 32, TileMind's padded spatial stream and KCRS weights. */
float I[32][32][1158];
float W[32][32][3][3];
float bias[32];
float O[1114112];

void fwd_FLAT(void)
{
#pragma scop
    for (int p = 0; p < 1114112; ++p) {
        O[p] = bias[(p / 1088 % 32)];
        for (int c = 0; c < 32; ++c)
            for (int q = 0; q < 9; ++q)
                O[p] += I[(p / 34816)][(c)][(p % 1088) + 34 * (q / 3) + (q % 3)] * W[(p / 1088 % 32)][(c)][(q / 3)][(q % 3)];
    }
#pragma endscop
}

/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][16384];

void fwd_NCHW(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 16384; ++p) {
            O[n][p] = bias[(p / 256)];
            for (int c = 0; c < 64; ++c)
                for (int q = 0; q < 9; ++q)
                    O[n][p] += I[(n)][(c)][(p / 16 % 16) + (q / 3)][(p % 16) + (q % 3)] * W[(p / 256)][(c)][(q / 3)][(q % 3)];
        }
#pragma endscop
}
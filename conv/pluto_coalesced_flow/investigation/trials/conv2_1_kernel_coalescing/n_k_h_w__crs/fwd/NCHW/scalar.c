/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float W[64][32][3][3];
float bias[64];
float O[32][64][16][16];

void fwd_NCHW(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w) {
                    O[n][k][h][w] = bias[(k)];
                    for (int q = 0; q < 288; ++q)
                        O[n][k][h][w] += I[(n)][(q / 9)][(h) + (q / 3 % 3)][(w) + (q % 3)] * W[(k)][(q / 9)][(q / 3 % 3)][(q % 3)];
                }
#pragma endscop
}
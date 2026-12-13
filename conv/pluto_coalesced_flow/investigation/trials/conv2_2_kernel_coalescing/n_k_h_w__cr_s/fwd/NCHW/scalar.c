/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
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
                    for (int q = 0; q < 192; ++q)
                        for (int s = 0; s < 3; ++s)
                            O[n][k][h][w] += I[(n)][(q / 3)][(h) + (q % 3)][(w) + (s)] * W[(k)][(q / 3)][(q % 3)][(s)];
                }
#pragma endscop
}
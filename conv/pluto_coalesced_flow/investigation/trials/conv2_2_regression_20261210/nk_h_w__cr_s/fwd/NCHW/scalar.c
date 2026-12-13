/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[2048][16][16];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w) {
                O[p][h][w] = bias[(p % 64)];
                for (int q = 0; q < 192; ++q)
                    for (int s = 0; s < 3; ++s)
                        O[p][h][w] += I[(p / 64)][(q / 3)][(h) + (q % 3)][(w) + (s)] * W[(p % 64)][(q / 3)][(q % 3)][(s)];
            }
#pragma endscop
}
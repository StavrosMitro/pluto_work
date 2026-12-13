/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][1024][16];

void fwd_NCHW(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 1024; ++p)
            for (int w = 0; w < 16; ++w) {
                O[n][p][w] = bias[(p / 16)];
                for (int q = 0; q < 192; ++q)
                    for (int s = 0; s < 3; ++s)
                        O[n][p][w] += I[(n)][(q / 3)][(p % 16) + (q % 3)][(w) + (s)] * W[(p / 16)][(q / 3)][(q % 3)][(s)];
            }
#pragma endscop
}
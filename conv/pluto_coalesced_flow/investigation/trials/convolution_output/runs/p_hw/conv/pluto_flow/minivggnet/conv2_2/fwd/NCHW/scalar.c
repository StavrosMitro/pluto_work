/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][256];

void fwd_NCHW(void)
{
#pragma scop

    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int p = 0; p < 256; ++p) {
                    O[n][k][p] = bias[k];
                    for (int q = 0; q < 576; ++q)
                        O[n][k][p] += I[n][(q / 9)][(p / 16) + ((q / 3) % 3)][(p % 16) + (q % 3)] * W[k][(q / 9)][((q / 3) % 3)][(q % 3)];
                }

#pragma endscop
}
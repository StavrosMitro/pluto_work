/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float W[3][3][32][64];
float bias[64];
float O[32][16][16][64];
float R[32][16][16][64];

void forward_relu(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w)
                for (int k = 0; k < 64; ++k) {
                    O[n][h][w][k] = bias[(k)];
                    for (int q = 0; q < 9; ++q)
                        for (int c = 0; c < 32; ++c)
                            O[n][h][w][k] += I[(n)][(h) + (q / 3)][(w) + (q % 3)][(c)] * W[(q / 3)][(q % 3)][(c)][(k)];
                }

    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w)
                for (int k = 0; k < 64; ++k)
                    R[n][h][w][k] = O[n][h][w][k] > 0.0f ? O[n][h][w][k] : 0.0f;
#pragma endscop
}

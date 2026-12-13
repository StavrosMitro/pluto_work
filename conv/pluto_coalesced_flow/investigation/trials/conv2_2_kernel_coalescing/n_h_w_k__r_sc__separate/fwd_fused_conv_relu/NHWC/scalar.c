/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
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
                    for (int r = 0; r < 3; ++r)
                        for (int q = 0; q < 192; ++q)
                            O[n][h][w][k] += I[(n)][(h) + (r)][(w) + (q / 64)][(q % 64)] * W[(r)][(q / 64)][(q % 64)][(k)];
                }

    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w)
                for (int k = 0; k < 64; ++k)
                    R[n][h][w][k] = O[n][h][w][k] > 0.0f ? O[n][h][w][k] : 0.0f;
#pragma endscop
}

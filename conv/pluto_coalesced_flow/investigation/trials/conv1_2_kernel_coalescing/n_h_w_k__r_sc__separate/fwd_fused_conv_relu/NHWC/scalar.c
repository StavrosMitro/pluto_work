/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];

void forward_relu(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            for (int w = 0; w < 32; ++w)
                for (int k = 0; k < 32; ++k) {
                    O[n][h][w][k] = bias[(k)];
                    for (int r = 0; r < 3; ++r)
                        for (int q = 0; q < 96; ++q)
                            O[n][h][w][k] += I[(n)][(h) + (r)][(w) + (q / 32)][(q % 32)] * W[(r)][(q / 32)][(q % 32)][(k)];
                }

    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            for (int w = 0; w < 32; ++w)
                for (int k = 0; k < 32; ++k)
                    R[n][h][w][k] = O[n][h][w][k] > 0.0f ? O[n][h][w][k] : 0.0f;
#pragma endscop
}

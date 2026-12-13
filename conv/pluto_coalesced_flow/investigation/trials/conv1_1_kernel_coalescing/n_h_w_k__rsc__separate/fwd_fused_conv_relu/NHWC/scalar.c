/* conv1_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][3];
float W[3][3][3][32];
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
                    for (int q = 0; q < 27; ++q)
                        O[n][h][w][k] += I[(n)][(h) + (q / 9)][(w) + (q / 3 % 3)][(q % 3)] * W[(q / 9)][(q / 3 % 3)][(q % 3)][(k)];
                }

    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            for (int w = 0; w < 32; ++w)
                for (int k = 0; k < 32; ++k)
                    R[n][h][w][k] = O[n][h][w][k] > 0.0f ? O[n][h][w][k] : 0.0f;
#pragma endscop
}

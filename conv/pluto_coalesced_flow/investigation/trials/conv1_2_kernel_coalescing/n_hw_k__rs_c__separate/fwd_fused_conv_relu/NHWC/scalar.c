/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][1024][32];
float R[32][1024][32];

void forward_relu(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 1024; ++p)
            for (int k = 0; k < 32; ++k) {
                O[n][p][k] = bias[(k)];
                for (int q = 0; q < 9; ++q)
                    for (int c = 0; c < 32; ++c)
                        O[n][p][k] += I[(n)][(p / 32) + (q / 3)][(p % 32) + (q % 3)][(c)] * W[(q / 3)][(q % 3)][(c)][(k)];
            }

    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 1024; ++p)
            for (int k = 0; k < 32; ++k)
                R[n][p][k] = O[n][p][k] > 0.0f ? O[n][p][k] : 0.0f;
#pragma endscop
}

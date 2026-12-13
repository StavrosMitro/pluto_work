/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][256][64];
float R[32][256][64];

void forward_relu(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 256; ++p)
            for (int k = 0; k < 64; ++k) {
                O[n][p][k] = bias[(k)];
                for (int r = 0; r < 3; ++r)
                    for (int q = 0; q < 192; ++q)
                        O[n][p][k] += I[(n)][(p / 16) + (r)][(p % 16) + (q / 64)][(q % 64)] * W[(r)][(q / 64)][(q % 64)][(k)];
            }

    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 256; ++p)
            for (int k = 0; k < 64; ++k)
                R[n][p][k] = O[n][p][k] > 0.0f ? O[n][p][k] : 0.0f;
#pragma endscop
}

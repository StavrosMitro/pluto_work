/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[8192][64];
float R[8192][64];

void forward_relu(void)
{
#pragma scop

    for (int p = 0; p < 8192; ++p)
                for (int k = 0; k < 64; ++k) {
                    O[p][k] = bias[k];
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            for (int c = 0; c < 64; ++c)
                                O[p][k] += I[(p / 256)][((p / 16) % 16) + r][(p % 16) + s][c] * W[r][s][c][k];
                }

    for (int p = 0; p < 8192; ++p)
                for (int k = 0; k < 64; ++k)
                    R[p][k] = O[p][k] > 0.0f ? O[p][k] : 0.0f;
#pragma endscop
}

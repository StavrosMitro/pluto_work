/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float W[3][3][32][64];
float bias[64];
float O[512][16][64];
float R[512][16][64];

void forward_relu(void)
{
#pragma scop

    for (int p = 0; p < 512; ++p)
            for (int w = 0; w < 16; ++w)
                for (int k = 0; k < 64; ++k) {
                    O[p][w][k] = bias[k];
                    for (int q = 0; q < 288; ++q)
                        O[p][w][k] += I[(p / 16)][(p % 16) + (q / 96)][w + ((q / 32) % 3)][(q % 32)] * W[(q / 96)][((q / 32) % 3)][(q % 32)][k];
                }

    for (int p = 0; p < 512; ++p)
            for (int w = 0; w < 16; ++w)
                for (int k = 0; k < 64; ++k)
                    R[p][w][k] = O[p][w][k] > 0.0f ? O[p][w][k] : 0.0f;
#pragma endscop
}

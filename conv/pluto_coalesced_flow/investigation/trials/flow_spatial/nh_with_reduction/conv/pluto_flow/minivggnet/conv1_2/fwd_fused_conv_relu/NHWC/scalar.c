/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[1024][32][32];
float R[1024][32][32];

void forward_relu(void)
{
#pragma scop

    for (int p = 0; p < 1024; ++p)
            for (int w = 0; w < 32; ++w)
                for (int k = 0; k < 32; ++k) {
                    O[p][w][k] = bias[k];
                    for (int q = 0; q < 288; ++q)
                        O[p][w][k] += I[(p / 32)][(p % 32) + (q / 96)][w + ((q / 32) % 3)][(q % 32)] * W[(q / 96)][((q / 32) % 3)][(q % 32)][k];
                }

    for (int p = 0; p < 1024; ++p)
            for (int w = 0; w < 32; ++w)
                for (int k = 0; k < 32; ++k)
                    R[p][w][k] = O[p][w][k] > 0.0f ? O[p][w][k] : 0.0f;
#pragma endscop
}

/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32768][32];
float R[32768][32];

void forward_relu(void)
{
#pragma scop

    for (int p = 0; p < 32768; ++p)
                for (int k = 0; k < 32; ++k) {
                    O[p][k] = bias[k];
                    for (int q = 0; q < 288; ++q)
                        O[p][k] += I[(p / 1024)][((p / 32) % 32) + (q / 96)][(p % 32) + ((q / 32) % 3)][(q % 32)] * W[(q / 96)][((q / 32) % 3)][(q % 32)][k];
                }

    for (int p = 0; p < 32768; ++p)
                for (int k = 0; k < 32; ++k)
                    R[p][k] = O[p][k] > 0.0f ? O[p][k] : 0.0f;
#pragma endscop
}

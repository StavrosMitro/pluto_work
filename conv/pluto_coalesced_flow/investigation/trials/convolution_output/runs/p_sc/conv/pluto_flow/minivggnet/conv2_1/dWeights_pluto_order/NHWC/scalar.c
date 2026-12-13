/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float dW[3][96][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
#pragma scop

    for (int r = 0; r < 3; ++r)
        for (int p = 0; p < 96; ++p)
                for (int k = 0; k < 64; ++k) {
                    dW[r][p][k] = 0;
                    for (int q = 0; q < 8192; ++q)
                        dW[r][p][k] += I[(q / 256)][((q / 16) % 16) + r][(q % 16) + (p / 32)][(p % 32)] * dO[(q / 256)][((q / 16) % 16)][(q % 16)][k];
                }

#pragma endscop
}
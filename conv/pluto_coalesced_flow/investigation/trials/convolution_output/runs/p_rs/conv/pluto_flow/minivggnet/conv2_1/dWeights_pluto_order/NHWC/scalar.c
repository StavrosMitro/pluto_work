/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float dW[9][32][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
#pragma scop

    for (int p = 0; p < 9; ++p)
            for (int c = 0; c < 32; ++c)
                for (int k = 0; k < 64; ++k) {
                    dW[p][c][k] = 0;
                    for (int q = 0; q < 8192; ++q)
                        dW[p][c][k] += I[(q / 256)][((q / 16) % 16) + (p / 3)][(q % 16) + (p % 3)][c] * dO[(q / 256)][((q / 16) % 16)][(q % 16)][k];
                }

#pragma endscop
}
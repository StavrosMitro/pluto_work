/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float dW[576][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
#pragma scop

    for (int p = 0; p < 576; ++p)
                for (int k = 0; k < 64; ++k) {
                    dW[p][k] = 0;
                    for (int q = 0; q < 8192; ++q)
                        dW[p][k] += I[(q / 256)][((q / 16) % 16) + (p / 192)][(q % 16) + ((p / 64) % 3)][(p % 64)] * dO[(q / 256)][((q / 16) % 16)][(q % 16)][k];
                }

#pragma endscop
}
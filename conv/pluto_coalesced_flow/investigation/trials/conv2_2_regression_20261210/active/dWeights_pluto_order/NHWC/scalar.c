/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float dW[9][64][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
#pragma scop
    for (int p = 0; p < 9; ++p)
        for (int c = 0; c < 64; ++c)
            for (int k = 0; k < 64; ++k) {
                dW[p][c][k] = 0;
                for (int q = 0; q < 512; ++q)
                    for (int w = 0; w < 16; ++w)
                        dW[p][c][k] += I[(q / 16)][(q % 16) + (p / 3)][(w) + (p % 3)][(c)] * dO[(q / 16)][(q % 16)][(w)][(k)];
            }
#pragma endscop
}
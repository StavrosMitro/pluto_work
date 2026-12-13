/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float dW[3][3][32][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
#pragma scop
    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int c = 0; c < 32; ++c)
                for (int k = 0; k < 64; ++k) {
                    dW[r][s][c][k] = 0;
                    for (int n = 0; n < 32; ++n)
                        for (int q = 0; q < 256; ++q)
                            dW[r][s][c][k] += I[(n)][(q / 16) + (r)][(q % 16) + (s)][(c)] * dO[(n)][(q / 16)][(q % 16)][(k)];
                }
#pragma endscop
}
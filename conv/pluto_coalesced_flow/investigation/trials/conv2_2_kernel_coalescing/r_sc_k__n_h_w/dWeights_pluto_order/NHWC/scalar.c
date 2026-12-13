/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float dW[3][192][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
#pragma scop
    for (int r = 0; r < 3; ++r)
        for (int p = 0; p < 192; ++p)
            for (int k = 0; k < 64; ++k) {
                dW[r][p][k] = 0;
                for (int n = 0; n < 32; ++n)
                    for (int h = 0; h < 16; ++h)
                        for (int w = 0; w < 16; ++w)
                            dW[r][p][k] += I[(n)][(h) + (r)][(w) + (p / 64)][(p % 64)] * dO[(n)][(h)][(w)][(k)];
            }
#pragma endscop
}
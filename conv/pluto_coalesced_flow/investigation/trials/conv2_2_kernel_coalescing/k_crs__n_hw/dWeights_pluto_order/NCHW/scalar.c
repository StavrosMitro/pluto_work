/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[64][576];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int p = 0; p < 576; ++p) {
            dW[k][p] = 0;
            for (int n = 0; n < 32; ++n)
                for (int q = 0; q < 256; ++q)
                    dW[k][p] += I[(n)][(p / 9)][(q / 16) + (p / 3 % 3)][(q % 16) + (p % 3)] * dO[(n)][(k)][(q / 16)][(q % 16)];
        }
#pragma endscop
}
/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float dW[64][288];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int p = 0; p < 288; ++p) {
            dW[k][p] = 0;
            for (int q = 0; q < 512; ++q)
                for (int w = 0; w < 16; ++w)
                    dW[k][p] += I[(q / 16)][(p / 9)][(q % 16) + (p / 3 % 3)][(w) + (p % 3)] * dO[(q / 16)][(k)][(q % 16)][(w)];
        }
#pragma endscop
}
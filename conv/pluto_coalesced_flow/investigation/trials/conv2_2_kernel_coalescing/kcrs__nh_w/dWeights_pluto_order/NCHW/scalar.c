/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[36864];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 36864; ++p) {
        dW[p] = 0;
        for (int q = 0; q < 512; ++q)
            for (int w = 0; w < 16; ++w)
                dW[p] += I[(q / 16)][(p / 9 % 64)][(q % 16) + (p / 3 % 3)][(w) + (p % 3)] * dO[(q / 16)][(p / 576)][(q % 16)][(w)];
    }
#pragma endscop
}
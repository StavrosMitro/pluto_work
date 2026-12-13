/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[36864];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 36864; ++p) {
        dW[p] = 0;
        for (int n = 0; n < 32; ++n)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w)
                    dW[p] += I[(n)][(p / 9 % 64)][(h) + (p / 3 % 3)][(w) + (p % 3)] * dO[(n)][(p / 576)][(h)][(w)];
    }
#pragma endscop
}
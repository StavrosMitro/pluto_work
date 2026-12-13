/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float dW[12288][3];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 12288; ++p)
        for (int s = 0; s < 3; ++s) {
            dW[p][s] = 0;
            for (int n = 0; n < 32; ++n)
                for (int q = 0; q < 256; ++q)
                    dW[p][s] += I[(n)][(p / 3 % 64)][(q / 16) + (p % 3)][(q % 16) + (s)] * dO[(n)][(p / 192)][(q / 16)][(q % 16)];
        }
#pragma endscop
}
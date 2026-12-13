/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float dW[288][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
#pragma scop
    for (int p = 0; p < 288; ++p)
        for (int k = 0; k < 64; ++k) {
            dW[p][k] = 0;
            for (int n = 0; n < 32; ++n)
                for (int q = 0; q < 256; ++q)
                    dW[p][k] += I[(n)][(q / 16) + (p / 96)][(q % 16) + (p / 32 % 3)][(p % 32)] * dO[(n)][(q / 16)][(q % 16)][(k)];
        }
#pragma endscop
}
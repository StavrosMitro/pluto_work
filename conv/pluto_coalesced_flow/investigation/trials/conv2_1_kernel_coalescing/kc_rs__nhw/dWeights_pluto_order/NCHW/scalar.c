/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float dW[2048][9];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int x = 0; x < 9; ++x) {
            dW[p][x] = 0;
            for (int q = 0; q < 8192; ++q)
                dW[p][x] += I[(q / 256)][(p % 32)][(q / 16 % 16) + (x / 3)][(q % 16) + (x % 3)] * dO[(q / 256)][(p / 32)][(q / 16 % 16)][(q % 16)];
        }
#pragma endscop
}
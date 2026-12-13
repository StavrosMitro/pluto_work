/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float dW[9][32][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
#pragma scop
    for (int p = 0; p < 9; ++p)
        for (int c = 0; c < 32; ++c)
            for (int k = 0; k < 32; ++k) {
                dW[p][c][k] = 0;
                for (int n = 0; n < 32; ++n)
                    for (int q = 0; q < 1024; ++q)
                        dW[p][c][k] += I[(n)][(q / 32) + (p / 3)][(q % 32) + (p % 3)][(c)] * dO[(n)][(q / 32)][(q % 32)][(k)];
            }
#pragma endscop
}
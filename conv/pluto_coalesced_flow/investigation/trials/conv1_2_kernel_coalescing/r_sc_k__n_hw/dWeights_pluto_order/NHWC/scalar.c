/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float dW[3][96][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
#pragma scop
    for (int r = 0; r < 3; ++r)
        for (int p = 0; p < 96; ++p)
            for (int k = 0; k < 32; ++k) {
                dW[r][p][k] = 0;
                for (int n = 0; n < 32; ++n)
                    for (int q = 0; q < 1024; ++q)
                        dW[r][p][k] += I[(n)][(q / 32) + (r)][(q % 32) + (p / 32)][(p % 32)] * dO[(n)][(q / 32)][(q % 32)][(k)];
            }
#pragma endscop
}
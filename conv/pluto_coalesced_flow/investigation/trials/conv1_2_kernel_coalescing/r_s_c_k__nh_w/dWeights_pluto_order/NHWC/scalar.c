/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float dW[3][3][32][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
#pragma scop
    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int c = 0; c < 32; ++c)
                for (int k = 0; k < 32; ++k) {
                    dW[r][s][c][k] = 0;
                    for (int q = 0; q < 1024; ++q)
                        for (int w = 0; w < 32; ++w)
                            dW[r][s][c][k] += I[(q / 32)][(q % 32) + (r)][(w) + (s)][(c)] * dO[(q / 32)][(q % 32)][(w)][(k)];
                }
#pragma endscop
}
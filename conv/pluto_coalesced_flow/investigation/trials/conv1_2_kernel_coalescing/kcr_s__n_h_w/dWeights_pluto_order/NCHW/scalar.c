/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[3072][3];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 3072; ++p)
        for (int s = 0; s < 3; ++s) {
            dW[p][s] = 0;
            for (int n = 0; n < 32; ++n)
                for (int h = 0; h < 32; ++h)
                    for (int w = 0; w < 32; ++w)
                        dW[p][s] += I[(n)][(p / 3 % 32)][(h) + (p % 3)][(w) + (s)] * dO[(n)][(p / 96)][(h)][(w)];
        }
#pragma endscop
}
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
                for (int q = 0; q < 1024; ++q)
                    dW[p][s] += I[(n)][(p / 3 % 32)][(q / 32) + (p % 3)][(q % 32) + (s)] * dO[(n)][(p / 96)][(q / 32)][(q % 32)];
        }
#pragma endscop
}
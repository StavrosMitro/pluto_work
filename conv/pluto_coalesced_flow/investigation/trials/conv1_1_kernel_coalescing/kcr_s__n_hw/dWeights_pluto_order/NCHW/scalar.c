/* conv1_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][3][34][34];
float dW[288][3];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 288; ++p)
        for (int s = 0; s < 3; ++s) {
            dW[p][s] = 0;
            for (int n = 0; n < 32; ++n)
                for (int q = 0; q < 1024; ++q)
                    dW[p][s] += I[(n)][(p / 3 % 3)][(q / 32) + (p % 3)][(q % 32) + (s)] * dO[(n)][(p / 9)][(q / 32)][(q % 32)];
        }
#pragma endscop
}
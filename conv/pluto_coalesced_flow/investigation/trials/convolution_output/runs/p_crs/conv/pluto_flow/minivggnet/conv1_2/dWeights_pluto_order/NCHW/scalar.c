/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float dW[32][288];
float dO[32][32][32][32];

void dWeights_NCHW(void)
{
#pragma scop

    for (int k = 0; k < 32; ++k)
        for (int p = 0; p < 288; ++p) {
                    dW[k][p] = 0;
                    for (int q = 0; q < 32768; ++q)
                        dW[k][p] += I[(q / 1024)][(p / 9)][((q / 32) % 32) + ((p / 3) % 3)][(q % 32) + (p % 3)] * dO[(q / 1024)][k][((q / 32) % 32)][(q % 32)];
                }

#pragma endscop
}
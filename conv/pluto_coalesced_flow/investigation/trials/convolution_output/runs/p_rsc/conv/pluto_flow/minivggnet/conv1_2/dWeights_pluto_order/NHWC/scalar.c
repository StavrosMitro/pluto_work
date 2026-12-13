/* conv1_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][34][34][32];
float dW[288][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
#pragma scop

    for (int p = 0; p < 288; ++p)
                for (int k = 0; k < 32; ++k) {
                    dW[p][k] = 0;
                    for (int q = 0; q < 32768; ++q)
                        dW[p][k] += I[(q / 1024)][((q / 32) % 32) + (p / 96)][(q % 32) + ((p / 32) % 3)][(p % 32)] * dO[(q / 1024)][((q / 32) % 32)][(q % 32)][k];
                }

#pragma endscop
}
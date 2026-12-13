/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float W[64][32][3][3];
float bias[64];
float O[32768][16];

void fwd_NCHW(void)
{
#pragma scop

    for (int p = 0; p < 32768; ++p)
                for (int w = 0; w < 16; ++w) {
                    O[p][w] = bias[((p / 16) % 64)];
                    for (int q = 0; q < 288; ++q)
                        O[p][w] += I[(p / 1024)][(q / 9)][(p % 16) + ((q / 3) % 3)][w + (q % 3)] * W[((p / 16) % 64)][(q / 9)][((q / 3) % 3)][(q % 3)];
                }

#pragma endscop
}
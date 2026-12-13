/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float W[64][32][3][3];
float bias[64];
float O[32][16384];

void fwd_NCHW(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 16384; ++p) {
            O[n][p] = bias[(p / 256)];
            for (int c = 0; c < 32; ++c)
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s)
                        O[n][p] += I[(n)][(c)][(p / 16 % 16) + (r)][(p % 16) + (s)] * W[(p / 256)][(c)][(r)][(s)];
        }
#pragma endscop
}
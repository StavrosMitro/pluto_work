/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[32][32768];

void fwd_NCHW(void)
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int p = 0; p < 32768; ++p) {
            O[n][p] = bias[(p / 1024)];
            for (int c = 0; c < 32; ++c)
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s)
                        O[n][p] += I[(n)][(c)][(p / 32 % 32) + (r)][(p % 32) + (s)] * W[(p / 1024)][(c)][(r)][(s)];
        }
#pragma endscop
}
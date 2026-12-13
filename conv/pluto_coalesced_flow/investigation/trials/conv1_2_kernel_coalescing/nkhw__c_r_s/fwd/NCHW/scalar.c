/* conv1_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[1048576];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 1048576; ++p) {
        O[p] = bias[(p / 1024 % 32)];
        for (int c = 0; c < 32; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    O[p] += I[(p / 32768)][(c)][(p / 32 % 32) + (r)][(p % 32) + (s)] * W[(p / 1024 % 32)][(c)][(r)][(s)];
    }
#pragma endscop
}
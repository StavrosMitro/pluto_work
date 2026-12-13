/* conv1_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][3][34][34];
float W[32][3][3][3];
float bias[32];
float O[1048576];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 1048576; ++p) {
        O[p] = bias[(p / 1024 % 32)];
        for (int q = 0; q < 9; ++q)
            for (int s = 0; s < 3; ++s)
                O[p] += I[(p / 32768)][(q / 3)][(p / 32 % 32) + (q % 3)][(p % 32) + (s)] * W[(p / 1024 % 32)][(q / 3)][(q % 3)][(s)];
    }
#pragma endscop
}
/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float W[64][32][3][3];
float bias[64];
float O[524288];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 524288; ++p) {
        O[p] = bias[(p / 256 % 64)];
        for (int c = 0; c < 32; ++c)
            for (int q = 0; q < 9; ++q)
                O[p] += I[(p / 16384)][(c)][(p / 16 % 16) + (q / 3)][(p % 16) + (q % 3)] * W[(p / 256 % 64)][(c)][(q / 3)][(q % 3)];
    }
#pragma endscop
}
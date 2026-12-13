/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[524288];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 524288; ++p) {
        O[p] = bias[(p / 256 % 64)];
        for (int c = 0; c < 64; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    O[p] += I[(p / 16384)][(c)][(p / 16 % 16) + (r)][(p % 16) + (s)] * W[(p / 256 % 64)][(c)][(r)][(s)];
    }
#pragma endscop
}
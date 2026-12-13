/* conv2_1, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][32][18][18];
float W[64][32][3][3];
float bias[64];
float O[2048][256];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 2048; ++p)
        for (int x = 0; x < 256; ++x) {
            O[p][x] = bias[(p % 64)];
            for (int c = 0; c < 32; ++c)
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s)
                        O[p][x] += I[(p / 64)][(c)][(x / 16) + (r)][(x % 16) + (s)] * W[(p % 64)][(c)][(r)][(s)];
        }
#pragma endscop
}
/* conv2_2, batch 32, pre-padded NCHW input and KCRS weights. */
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32768][16];

void fwd_NCHW(void)
{
#pragma scop
    for (int p = 0; p < 32768; ++p)
        for (int w = 0; w < 16; ++w) {
            O[p][w] = bias[(p / 16 % 64)];
            for (int c = 0; c < 64; ++c)
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s)
                        O[p][w] += I[(p / 1024)][(c)][(p % 16) + (r)][(w) + (s)] * W[(p / 16 % 64)][(c)][(r)][(s)];
        }
#pragma endscop
}
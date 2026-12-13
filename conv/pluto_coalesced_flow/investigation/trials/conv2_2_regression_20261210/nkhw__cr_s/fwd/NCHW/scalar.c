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
        for (int q = 0; q < 192; ++q)
            for (int s = 0; s < 3; ++s)
                O[p] += I[(p / 16384)][(q / 3)][(p / 16 % 16) + (q % 3)][(p % 16) + (s)] * W[(p / 256 % 64)][(q / 3)][(q % 3)][(s)];
    }
#pragma endscop
}
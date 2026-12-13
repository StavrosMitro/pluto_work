float I[32][4096], W[4096][512], O[32][512], bias[512];
float R[32][512];

void kernel(void)
{
    for (int kb = 0; kb < 4; ++kb) {
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 128 * kb; k < 128 * kb + 128; ++k)
            O[n][k] = bias[k];
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 4096; ++c)
            for (int k = 128 * kb; k < 128 * kb + 128; ++k)
                O[n][k] += I[n][c] * W[c][k];
    for (int n = 0; n < 32; ++n)
        for (int k = 128 * kb; k < 128 * kb + 128; ++k)
            R[n][k] = O[n][k] > 0.0f ? O[n][k] : 0.0f;
#pragma endscop
    }
}

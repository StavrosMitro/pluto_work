float I[32][4096], dO[32][512], dW[4096][512];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 2097152; ++q)
        dW[(q / 512)][(q % 512)] = 0.0f;
    for (int q = 0; q < 2097152; ++q)
        for (int n = 0; n < 32; ++n)
            dW[(q / 512)][(q % 512)] += I[n][(q / 512)] * dO[n][(q % 512)];
#pragma endscop
}

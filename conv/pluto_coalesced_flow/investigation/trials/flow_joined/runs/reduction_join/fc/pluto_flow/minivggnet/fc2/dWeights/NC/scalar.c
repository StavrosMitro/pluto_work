float I[32][512], dO[32][100], dW[512][100];

void kernel(void)
{
#pragma scop
    for (int q = 0; q < 51200; ++q)
        dW[(q / 100)][(q % 100)] = 0.0f;
    for (int q = 0; q < 51200; ++q)
        for (int n = 0; n < 32; ++n)
            dW[(q / 100)][(q % 100)] += I[n][(q / 100)] * dO[n][(q % 100)];
#pragma endscop
}

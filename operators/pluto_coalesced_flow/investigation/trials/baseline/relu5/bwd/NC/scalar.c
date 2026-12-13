void kernel(const float x[restrict 16384], float y[restrict 16384], const float dy[restrict 16384])
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 512; ++c)
            y[n * 512 + c] = x[n * 512 + c] > 0.0f ? dy[n * 512 + c] : 0.0f;
#pragma endscop
}

void kernel(const float x[restrict 1048576], float y[restrict 1048576], const float dy[restrict 1048576])
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int s = 0; s < 1024; ++s)
                y[(n * 32 + c) * 1024 + s] = x[(n * 32 + c) * 1024 + s] > 0.0f ? dy[(n * 32 + c) * 1024 + s] : 0.0f;
#pragma endscop
}

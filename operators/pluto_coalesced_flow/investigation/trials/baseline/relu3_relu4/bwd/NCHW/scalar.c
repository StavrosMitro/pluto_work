void kernel(const float x[restrict 524288], float y[restrict 524288], const float dy[restrict 524288])
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 64; ++c)
            for (int s = 0; s < 256; ++s)
                y[(n * 64 + c) * 256 + s] = x[(n * 64 + c) * 256 + s] > 0.0f ? dy[(n * 64 + c) * 256 + s] : 0.0f;
#pragma endscop
}

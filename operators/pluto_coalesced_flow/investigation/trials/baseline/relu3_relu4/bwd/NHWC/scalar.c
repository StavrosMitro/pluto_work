void kernel(const float x[restrict 524288], float y[restrict 524288], const float dy[restrict 524288])
{
#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int s = 0; s < 256; ++s)
            for (int c = 0; c < 64; ++c)
                y[(n * 256 + s) * 64 + c] = x[(n * 256 + s) * 64 + c] > 0.0f ? dy[(n * 256 + s) * 64 + c] : 0.0f;
#pragma endscop
}

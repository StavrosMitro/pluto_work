void kernel(const float x[restrict 16384], float y[restrict 16384], const float dy[restrict 16384])
{
#pragma scop
    for (int p = 0; p < 16384; ++p)
        y[p] = x[p] > 0.0f ? dy[p] : 0.0f;
#pragma endscop
}

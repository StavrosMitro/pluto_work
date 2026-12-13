void kernel(const float x[restrict 1048576], float y[restrict 1048576], const float dy[restrict 1048576])
{
#pragma scop
    for (int p = 0; p < 1048576; ++p)
        y[p] = x[p] > 0.0f ? dy[p] : 0.0f;
#pragma endscop
}

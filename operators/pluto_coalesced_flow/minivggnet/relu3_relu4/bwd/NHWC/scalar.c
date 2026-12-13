void kernel(const float x[restrict 524288], float y[restrict 524288], const float dy[restrict 524288])
{
#pragma scop
    for (int p = 0; p < 524288; ++p)
        y[p] = x[p] > 0.0f ? dy[p] : 0.0f;
#pragma endscop
}

#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float d_output[restrict M][C], const float x_norm[restrict M][C],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict M][C], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict M][C],
            float inv[restrict C])
{
#pragma scop
    for (int c = 0; c < C; ++c) {
        d_gamma[c] = 0.0f;
        d_beta[c] = 0.0f;
        S1[c] = 0.0f;
        S2[c] = 0.0f;
        for (int q = 0; q < 32768; ++q) {
            dxnorm[q][c] = d_output[q][c] * gamma[c];
            d_gamma[c] += x_norm[q][c] * d_output[q][c];
            d_beta[c] += d_output[q][c];
            S1[c] += dxnorm[q][c];
            S2[c] += dxnorm[q][c] * x_norm[q][c];
        }
        inv[c] = 1.0f / sqrtf(variance[c] + 1.0e-5f);
    }

    for (int c = 0; c < C; ++c)
        for (int q = 0; q < 32768; ++q)
            d_input[q][c] = inv[c] * (dxnorm[q][c] - (S1[c] + x_norm[q][c] * S2[c]) * (1.0f / M));
#pragma endscop
}

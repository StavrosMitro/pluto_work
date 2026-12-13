#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float d_output[restrict N][C][S], const float x_norm[restrict N][C][S],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict N][C][S], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict N][C][S],
            float inv[restrict C])
{
#pragma scop
    for (int c = 0; c < C; ++c) {
        d_gamma[c] = 0.0f;
        d_beta[c] = 0.0f;
        S1[c] = 0.0f;
        S2[c] = 0.0f;
        for (int n = 0; n < N; ++n)
            for (int s = 0; s < S; ++s) {
                dxnorm[n][c][s] = d_output[n][c][s] * gamma[c];
                d_gamma[c] += x_norm[n][c][s] * d_output[n][c][s];
                d_beta[c] += d_output[n][c][s];
                S1[c] += dxnorm[n][c][s];
                S2[c] += dxnorm[n][c][s] * x_norm[n][c][s];
            }
        inv[c] = 1.0f / sqrtf(variance[c] + 1.0e-5f);
    }

    for (int c = 0; c < C; ++c)
        for (int n = 0; n < N; ++n)
            for (int s = 0; s < S; ++s)
                d_input[n][c][s] = inv[c] * (dxnorm[n][c][s] - (S1[c] + x_norm[n][c][s] * S2[c]) * (1.0f / M));
#pragma endscop
}

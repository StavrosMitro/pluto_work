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
        for (int p = 0; p < M; ++p) {
                dxnorm[p / S][c][p % S] = d_output[p / S][c][p % S] * gamma[c];
                d_gamma[c] += x_norm[p / S][c][p % S] * d_output[p / S][c][p % S];
                d_beta[c] += d_output[p / S][c][p % S];
                S1[c] += dxnorm[p / S][c][p % S];
                S2[c] += dxnorm[p / S][c][p % S] * x_norm[p / S][c][p % S];
            }
        inv[c] = 1.0f / sqrtf(variance[c] + 1.0e-5f);
    }

    for (int c = 0; c < C; ++c)
        for (int p = 0; p < M; ++p)
                d_input[p / S][c][p % S] = inv[c] * (dxnorm[p / S][c][p % S] - (S1[c] + x_norm[p / S][c][p % S] * S2[c]) * (1.0f / M));
#pragma endscop
}

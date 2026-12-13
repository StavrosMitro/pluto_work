#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float input[restrict N][C][S], float output[restrict N][C][S], float x_norm[restrict N][C][S],
            const float gamma[restrict C], const float beta[restrict C],
            float mean[restrict C], float variance[restrict C],
            float running_mean[restrict C], float running_var[restrict C],
            float sum[restrict C], float sq[restrict C], float inv[restrict C])
{
#pragma scop
    /* Commit each statistic at the last point of its own reduction domain. */
    for (int c = 0; c < C; ++c)
        for (int n = 0; n < N; ++n)
            for (int s = 0; s < S; ++s) {
                if (n == 0 && s == 0)
                    sum[c] = 0.0f;
                sum[c] += input[n][c][s];
                if (n == N - 1 && s == S - 1)
                    mean[c] = sum[c] * (1.0f / M);
            }

    for (int c = 0; c < C; ++c)
        for (int n = 0; n < N; ++n)
            for (int s = 0; s < S; ++s) {
                if (n == 0 && s == 0)
                    sq[c] = 0.0f;
                sq[c] += (input[n][c][s] - mean[c]) * (input[n][c][s] - mean[c]);
                if (n == N - 1 && s == S - 1) {
                    variance[c] = sq[c] * (1.0f / M);
                    running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
                    running_var[c] = (1.0f - 0.1f) * running_var[c] +
                                     0.1f * (variance[c] * ((float)M / (M - 1)));
                    inv[c] = 1.0f / sqrtf(variance[c] + 1.0e-5f);
                }
            }

    for (int c = 0; c < C; ++c)
        for (int n = 0; n < N; ++n)
            for (int s = 0; s < S; ++s) {
                x_norm[n][c][s] = (input[n][c][s] - mean[c]) * inv[c];
                output[n][c][s] = gamma[c] * x_norm[n][c][s] + beta[c];
            }
#pragma endscop
}

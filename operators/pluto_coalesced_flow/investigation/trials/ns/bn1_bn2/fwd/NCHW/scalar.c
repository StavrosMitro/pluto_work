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
        for (int p = 0; p < M; ++p) {
                if (p == 0)
                    sum[c] = 0.0f;
                sum[c] += input[p / S][c][p % S];
                if (p == M - 1)
                    mean[c] = sum[c] * (1.0f / M);
            }

    for (int c = 0; c < C; ++c)
        for (int p = 0; p < M; ++p) {
                if (p == 0)
                    sq[c] = 0.0f;
                sq[c] += (input[p / S][c][p % S] - mean[c]) * (input[p / S][c][p % S] - mean[c]);
                if (p == M - 1) {
                    variance[c] = sq[c] * (1.0f / M);
                    running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
                    running_var[c] = (1.0f - 0.1f) * running_var[c] +
                                     0.1f * (variance[c] * ((float)M / (M - 1)));
                    inv[c] = 1.0f / sqrtf(variance[c] + 1.0e-5f);
                }
            }

    for (int c = 0; c < C; ++c)
        for (int p = 0; p < M; ++p) {
                x_norm[p / S][c][p % S] = (input[p / S][c][p % S] - mean[c]) * inv[c];
                output[p / S][c][p % S] = gamma[c] * x_norm[p / S][c][p % S] + beta[c];
            }
#pragma endscop
}

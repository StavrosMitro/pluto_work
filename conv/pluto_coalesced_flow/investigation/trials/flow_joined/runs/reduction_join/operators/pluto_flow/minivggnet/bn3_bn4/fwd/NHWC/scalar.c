#include <math.h>

#define N 32
#define C 64
#define S 256
#define M (N * S)

void kernel(const float input[restrict N][S][C], float output[restrict N][S][C], float x_norm[restrict N][S][C],
            const float gamma[restrict C], const float beta[restrict C],
            float mean[restrict C], float variance[restrict C],
            float running_mean[restrict C], float running_var[restrict C],
            float sum[restrict C], float sq[restrict C], float inv[restrict C])
{
#pragma scop
    /* Commit each statistic at the last point of its own reduction domain. */
    for (int c = 0; c < C; ++c)
        for (int q = 0; q < 8192; ++q) {
            if ((q / 256) == 0 && (q % 256) == 0)
                sum[c] = 0.0f;
            sum[c] += input[(q / 256)][(q % 256)][c];
            if ((q / 256) == N - 1 && (q % 256) == S - 1)
                mean[c] = sum[c] * (1.0f / M);
        }

    for (int c = 0; c < C; ++c)
        for (int q = 0; q < 8192; ++q) {
            if ((q / 256) == 0 && (q % 256) == 0)
                sq[c] = 0.0f;
            sq[c] += (input[(q / 256)][(q % 256)][c] - mean[c]) * (input[(q / 256)][(q % 256)][c] - mean[c]);
            if ((q / 256) == N - 1 && (q % 256) == S - 1) {
                variance[c] = sq[c] * (1.0f / M);
                running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
                running_var[c] = (1.0f - 0.1f) * running_var[c] +
                                 0.1f * (variance[c] * ((float)M / (M - 1)));
                inv[c] = 1.0f / sqrtf(variance[c] + 1.0e-5f);
            }
        }

    for (int c = 0; c < C; ++c)
        for (int q = 0; q < 8192; ++q) {
            x_norm[(q / 256)][(q % 256)][c] = (input[(q / 256)][(q % 256)][c] - mean[c]) * inv[c];
            output[(q / 256)][(q % 256)][c] = gamma[c] * x_norm[(q / 256)][(q % 256)][c] + beta[c];
        }
#pragma endscop
}

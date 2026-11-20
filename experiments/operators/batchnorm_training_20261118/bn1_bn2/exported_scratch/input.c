#include <math.h>
#include <stddef.h>
/* NCHW, batch32, FP32 accumulation; supplied two-pass variance algorithm.
 * EPSILON preserves the original unsuffixed 0.00001 constant. */
void kernel(const float input[restrict 1048576], float output[restrict 1048576],
            float x_norm[restrict 1048576], const float gamma[restrict 32],
            const float beta[restrict 32], float mean[restrict 32],
            float variance[restrict 32], float running_mean[restrict 32],
            float running_var[restrict 32], float sum[restrict 32], float sq[restrict 32], float inv[restrict 32]) {
#pragma scop
    for (int c = 0; c < 32; c++) {
        const float factor = 1.0f / (32 * 1024);
        sum[c] = 0.0f;
        for (int p = 0; p < 32; p++) {
            for (int i = 0; i < 1024; i++) {
                sum[c] += input[(p * 32 + c) * 1024 + i];
            }
        }
        sum[c] *= factor;
        sq[c] = 0.0f;
        for (int p = 0; p < 32; p++) {
            for (int i = 0; i < 1024; i++) {
                float diff = input[(p * 32 + c) * 1024 + i] - sum[c];
                sq[c] += diff * diff;
            }
        }
        mean[c] = sum[c];
        variance[c] = sq[c] * factor;
    }
    for (int c = 0; c < 32; c++) {
        running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
        running_var[c] = (1.0f - 0.1f) * running_var[c]
                       + 0.1f * (variance[c] * ((float)(32 * 1024) / ((float)(32 * 1024) - 1.0f)));
    }
    for (int n = 0; n < 32; n++) {
        for (int cc = 0; cc < 32; cc++) {
            inv[cc] = 1.0f / sqrtf(variance[cc] + 0.00001);
            for (int s = 0; s < 1024; s++) {
                x_norm[(n * 32 + cc) * 1024 + s] =
                    (input[(n * 32 + cc) * 1024 + s] - mean[cc]) * inv[cc];
                output[(n * 32 + cc) * 1024 + s] =
                    gamma[cc] * x_norm[(n * 32 + cc) * 1024 + s] + beta[cc];
            }
        }
    }
#pragma endscop
}

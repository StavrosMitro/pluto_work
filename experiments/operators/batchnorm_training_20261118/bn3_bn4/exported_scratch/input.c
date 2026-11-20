#include <math.h>
#include <stddef.h>
/* NCHW, batch32, FP32 accumulation; supplied two-pass variance algorithm.
 * EPSILON preserves the original unsuffixed 0.00001 constant. */
void kernel(const float input[restrict 524288], float output[restrict 524288],
            float x_norm[restrict 524288], const float gamma[restrict 64],
            const float beta[restrict 64], float mean[restrict 64],
            float variance[restrict 64], float running_mean[restrict 64],
            float running_var[restrict 64], float sum[restrict 64], float sq[restrict 64], float inv[restrict 64]) {
#pragma scop
    for (int c = 0; c < 64; c++) {
        const float factor = 1.0f / (32 * 256);
        sum[c] = 0.0f;
        for (int p = 0; p < 32; p++) {
            for (int i = 0; i < 256; i++) {
                sum[c] += input[(p * 64 + c) * 256 + i];
            }
        }
        sum[c] *= factor;
        sq[c] = 0.0f;
        for (int p = 0; p < 32; p++) {
            for (int i = 0; i < 256; i++) {
                float diff = input[(p * 64 + c) * 256 + i] - sum[c];
                sq[c] += diff * diff;
            }
        }
        mean[c] = sum[c];
        variance[c] = sq[c] * factor;
    }
    for (int c = 0; c < 64; c++) {
        running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
        running_var[c] = (1.0f - 0.1f) * running_var[c]
                       + 0.1f * (variance[c] * ((float)(32 * 256) / ((float)(32 * 256) - 1.0f)));
    }
    for (int n = 0; n < 32; n++) {
        for (int cc = 0; cc < 64; cc++) {
            inv[cc] = 1.0f / sqrtf(variance[cc] + 0.00001);
            for (int s = 0; s < 256; s++) {
                x_norm[(n * 64 + cc) * 256 + s] =
                    (input[(n * 64 + cc) * 256 + s] - mean[cc]) * inv[cc];
                output[(n * 64 + cc) * 256 + s] =
                    gamma[cc] * x_norm[(n * 64 + cc) * 256 + s] + beta[cc];
            }
        }
    }
#pragma endscop
}

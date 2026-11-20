#include <math.h>
#include <stddef.h>
void kernel(const float input[restrict 32][512], float output[restrict 32][512],
            float x_norm[restrict 32][512], const float gamma[restrict 512],
            const float beta[restrict 512], float mean[restrict 512],
            float variance[restrict 512], float running_mean[restrict 512],
            float running_var[restrict 512], float sum[restrict 512],
            float sq[restrict 512], float inv[restrict 512]) {
#pragma scop
  for (int c = 0; c < 512; c++) {
    sum[c] = 0.0f;
    for (int n = 0; n < 32; n++) {
      sum[c] += input[n][c];
    }
    mean[c] = sum[c] * (1.0f / 32.0f);
    sq[c] = 0.0f;
    for (int n = 0; n < 32; n++) {
      sq[c] += (input[n][c] - mean[c]) * (input[n][c] - mean[c]);
    }
    variance[c] = sq[c] * (1.0f / 32.0f);
  }
  for (int c = 0; c < 512; c++) {
    running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
    running_var[c] =
        (1.0f - 0.1f) * running_var[c] + 0.1f * (variance[c] * (32.0f / 31.0f));
  }
  for (int n = 0; n < 32; n++) {
    for (int c = 0; c < 512; c++) {
      inv[c] = 1.0f / sqrtf(variance[c] + 0.00001);
      x_norm[n][c] = (input[n][c] - mean[c]) * inv[c];
      output[n][c] = gamma[c] * x_norm[n][c] + beta[c];
    }
  }
#pragma endscop
}

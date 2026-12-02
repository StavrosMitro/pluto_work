#include <math.h>
#include <stddef.h>
void kernel(const float d_output[restrict 32][512],
            const float x_norm[restrict 32][512],
            const float gamma[restrict 512], const float variance[restrict 512],
            float dxnorm[restrict 32][512], float d_gamma[restrict 512],
            float d_beta[restrict 512], float S1[restrict 512],
            float S2[restrict 512], float d_input[restrict 32][512],
            float inv[restrict 512]) {
#pragma scop
  for (int c = 0; c < 512; c++) {
    d_gamma[c] = 0.0f;
    d_beta[c] = 0.0f;
    S1[c] = 0.0f;
    S2[c] = 0.0f;
    for (int n = 0; n < 32; n++) {
      dxnorm[n][c] = d_output[n][c] * gamma[c];
      d_gamma[c] += x_norm[n][c] * d_output[n][c];
      d_beta[c] += d_output[n][c];
      S1[c] += dxnorm[n][c];
      S2[c] += dxnorm[n][c] * x_norm[n][c];
    }
  }
  for (int n = 0; n < 32; n++) {
    for (int c = 0; c < 512; c++) {
      inv[c] = 1.0f / sqrtf(variance[c] + 0.00001);
      d_input[n][c] =
          inv[c] * (dxnorm[n][c] - (S1[c] + x_norm[n][c] * S2[c]) / (float)32);
    }
  }
#pragma endscop
}

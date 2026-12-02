#include <math.h>
#include <stddef.h>
void kernel(const float d_output[restrict 32][64][256],
            const float x_norm[restrict 32][64][256],
            const float gamma[restrict 64], const float variance[restrict 64],
            float dxnorm[restrict 32][64][256], float d_gamma[restrict 64],
            float d_beta[restrict 64], float S1[restrict 64],
            float S2[restrict 64], float d_input[restrict 32][64][256],
            float inv[restrict 64]) {
#pragma scop
  for (int c = 0; c < 64; c++) {
    d_gamma[c] = 0.0f;
    d_beta[c] = 0.0f;
    S1[c] = 0.0f;
    S2[c] = 0.0f;
    for (int n = 0; n < 32; n++) {
      for (int s = 0; s < 256; s++) {
        dxnorm[n][c][s] = d_output[n][c][s] * gamma[c];
        d_gamma[c] += x_norm[n][c][s] * d_output[n][c][s];
        d_beta[c] += d_output[n][c][s];
        S1[c] += dxnorm[n][c][s];
        S2[c] += dxnorm[n][c][s] * x_norm[n][c][s];
      }
    }
  }
  for (int n = 0; n < 32; n++) {
    for (int c = 0; c < 64; c++) {
      inv[c] = 1.0f / sqrtf(variance[c] + 0.00001);
      for (int s = 0; s < 256; s++) {
        d_input[n][c][s] =
            inv[c] *
            (dxnorm[n][c][s] - (S1[c] + x_norm[n][c][s] * S2[c]) / (float)8192);
      }
    }
  }
#pragma endscop
}

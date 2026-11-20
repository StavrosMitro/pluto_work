#include <math.h>
#include <stddef.h>
void kernel(const float d_output[restrict 32][64][256],
            const float x_norm[restrict 32][64][256],
            const float gamma[restrict 64], const float variance[restrict 64],
            float dxnorm[restrict 32][64][256], float d_gamma[restrict 64],
            float d_beta[restrict 64], float S1[restrict 64],
            float S2[restrict 64], float d_input[restrict 32][64][256],
            float inv[restrict 64]) {
  for (int c = 0; c < 64; c++) {
    const float g = gamma[c];
    float dg = 0.0f, db = 0.0f, s1 = 0.0f, s2 = 0.0f;
    for (int n = 0; n < 32; n++) {
      for (int s = 0; s < 256; s++) {
        const float d = d_output[n][c][s], xn = x_norm[n][c][s];
        const float dxn = d * g;
        dxnorm[n][c][s] = dxn;
        dg += xn * d;
        db += d;
        s1 += dxn;
        s2 += dxn * xn;
      }
    }
    d_gamma[c] = dg;
    d_beta[c] = db;
    S1[c] = s1;
    S2[c] = s2;
  }
  for (int n = 0; n < 32; n++) {
    for (int c = 0; c < 64; c++) {
      const float inv_std = 1.0f / sqrtf(variance[c] + 0.00001);
      inv[c] = inv_std;
      const float s1_c = S1[c], s2_c = S2[c];
      for (int s = 0; s < 256; s++) {
        float dxn = dxnorm[n][c][s], xn = x_norm[n][c][s];
        float term = (s1_c + xn * s2_c) / (float)8192;
        d_input[n][c][s] = inv_std * (dxn - term);
      }
    }
  }
}

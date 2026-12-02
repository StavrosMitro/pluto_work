#include <math.h>
#include <stddef.h>
void kernel(const float d_output[restrict 32][512],
            const float x_norm[restrict 32][512],
            const float gamma[restrict 512], const float variance[restrict 512],
            float dxnorm[restrict 32][512], float d_gamma[restrict 512],
            float d_beta[restrict 512], float S1[restrict 512],
            float S2[restrict 512], float d_input[restrict 32][512],
            float inv[restrict 512]) {
  for (int c = 0; c < 512; c++) {
    const float g = gamma[c];
    float dg = 0.0f, db = 0.0f, s1 = 0.0f, s2 = 0.0f;
    for (int n = 0; n < 32; n++) {
      const float d = d_output[n][c], xn = x_norm[n][c];
      const float dxn = d * g;
      dxnorm[n][c] = dxn;
      dg += xn * d;
      db += d;
      s1 += dxn;
      s2 += dxn * xn;
    }
    d_gamma[c] = dg;
    d_beta[c] = db;
    S1[c] = s1;
    S2[c] = s2;
  }
  for (int n = 0; n < 32; n++) {
    for (int c = 0; c < 512; c++) {
      const float inv_std = 1.0f / sqrtf(variance[c] + 0.00001);
      inv[c] = inv_std;
      const float s1_c = S1[c], s2_c = S2[c];
      float dxn = dxnorm[n][c], xn = x_norm[n][c];
      float term = (s1_c + xn * s2_c) / (float)32;
      d_input[n][c] = inv_std * (dxn - term);
    }
  }
}

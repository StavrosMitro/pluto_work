#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

#include <math.h>
#include <stddef.h>
void kernel(const float d_output[restrict 32][512],
            const float x_norm[restrict 32][512],
            const float gamma[restrict 512], const float variance[restrict 512],
            float dxnorm[restrict 32][512], float d_gamma[restrict 512],
            float d_beta[restrict 512], float S1[restrict 512],
            float S2[restrict 512], float d_input[restrict 32][512],
            float inv[restrict 512]) {
  int s1, s2, s3, s4, s5;
  register int l0, u0;
#pragma scop



  for (s1 = 0; s1 <= 511; s1++) {
    dxnorm[0][s1] = (d_output[0][s1] * gamma[s1]);
    ;
    S2[s1] = 0.0f;
    ;
    S2[s1] += (dxnorm[0][s1] * x_norm[0][s1]);
    ;
    S1[s1] = 0.0f;
    ;
    S1[s1] += dxnorm[0][s1];
    ;
    d_beta[s1] = 0.0f;
    ;
    d_beta[s1] += d_output[0][s1];
    ;
    d_gamma[s1] = 0.0f;
    ;
    d_gamma[s1] += (x_norm[0][s1] * d_output[0][s1]);
    ;
    for (s2 = 1; s2 <= 29; s2++) {
      dxnorm[s2][s1] = (d_output[s2][s1] * gamma[s1]);
      ;
      S2[s1] += (dxnorm[s2][s1] * x_norm[s2][s1]);
      ;
      S1[s1] += dxnorm[s2][s1];
      ;
      d_beta[s1] += d_output[s2][s1];
      ;
      d_gamma[s1] += (x_norm[s2][s1] * d_output[s2][s1]);
      ;
    }
    dxnorm[30][s1] = (d_output[30][s1] * gamma[s1]);
    ;
    S2[s1] += (dxnorm[30][s1] * x_norm[30][s1]);
    ;
    S1[s1] += dxnorm[30][s1];
    ;
    inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
    ;
    d_beta[s1] += d_output[30][s1];
    ;
    d_gamma[s1] += (x_norm[30][s1] * d_output[30][s1]);
    ;
    dxnorm[31][s1] = (d_output[31][s1] * gamma[s1]);
    ;
    S2[s1] += (dxnorm[31][s1] * x_norm[31][s1]);
    ;
    S1[s1] += dxnorm[31][s1];
    ;
    d_input[0][s1] =
        (inv[s1] *
         (dxnorm[0][s1] - ((S1[s1] + (x_norm[0][s1] * S2[s1])) / ((float)32))));
    ;
    inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
    ;
    d_beta[s1] += d_output[31][s1];
    ;
    d_gamma[s1] += (x_norm[31][s1] * d_output[31][s1]);
    ;
    for (s2 = 32; s2 <= 61; s2++) {
      d_input[(s2 - 31)][s1] =
          (inv[s1] *
           (dxnorm[(s2 - 31)][s1] -
            ((S1[s1] + (x_norm[(s2 - 31)][s1] * S2[s1])) / ((float)32))));
      ;
      inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
      ;
    }
    d_input[31][s1] =
        (inv[s1] * (dxnorm[31][s1] -
                    ((S1[s1] + (x_norm[31][s1] * S2[s1])) / ((float)32))));
    ;
  }

#pragma endscop
}

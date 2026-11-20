#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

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
  int t1, t2, t3, t4, t5, t6, t7, t8;
  register int lbv, ubv;
  for (t5 = 0; t5 <= 511; t5++) {
    dxnorm[0][t5] = (d_output[0][t5] * gamma[t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    S2[t5] = 0.0f;
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    S2[t5] += (dxnorm[0][t5] * x_norm[0][t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    S1[t5] = 0.0f;
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    S1[t5] += dxnorm[0][t5];
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_beta[t5] = 0.0f;
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_beta[t5] += d_output[0][t5];
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_gamma[t5] = 0.0f;
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_gamma[t5] += (x_norm[0][t5] * d_output[0][t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    for (t7 = 1; t7 <= 29; t7++) {
      dxnorm[t7][t5] = (d_output[t7][t5] * gamma[t5]);
      ;
      S2[t5] += (dxnorm[t7][t5] * x_norm[t7][t5]);
      ;
      S1[t5] += dxnorm[t7][t5];
      ;
      d_beta[t5] += d_output[t7][t5];
      ;
      d_gamma[t5] += (x_norm[t7][t5] * d_output[t7][t5]);
      ;
    }
  }
  for (t5 = 0; t5 <= 511; t5++) {
    dxnorm[30][t5] = (d_output[30][t5] * gamma[t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    S2[t5] += (dxnorm[30][t5] * x_norm[30][t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    S1[t5] += dxnorm[30][t5];
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_beta[t5] += d_output[30][t5];
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_gamma[t5] += (x_norm[30][t5] * d_output[30][t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    dxnorm[31][t5] = (d_output[31][t5] * gamma[t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    S2[t5] += (dxnorm[31][t5] * x_norm[31][t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    S1[t5] += dxnorm[31][t5];
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_input[0][t5] =
        (inv[t5] *
         (dxnorm[0][t5] - ((S1[t5] + (x_norm[0][t5] * S2[t5])) / ((float)32))));
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_beta[t5] += d_output[31][t5];
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_gamma[t5] += (x_norm[31][t5] * d_output[31][t5]);
    ;
  }
  for (t5 = 0; t5 <= 511; t5++) {
    for (t7 = 32; t7 <= 61; t7++) {
      d_input[t7 - 31][t5] =
          (inv[t5] *
           (dxnorm[t7 - 31][t5] -
            ((S1[t5] + (x_norm[t7 - 31][t5] * S2[t5])) / ((float)32))));
      ;
      inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
      ;
    }
  }
  for (t5 = 0; t5 <= 511; t5++) {
    d_input[31][t5] =
        (inv[t5] * (dxnorm[31][t5] -
                    ((S1[t5] + (x_norm[31][t5] * S2[t5])) / ((float)32))));
    ;
  }
}

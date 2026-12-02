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
  int t1, t2, t3, t4, t5;
  register int lbv, ubv;
  for (t1 = 0; t1 <= 511; t1++) {
    dxnorm[0][t1] = (d_output[0][t1] * gamma[t1]);
    ;
    S2[t1] = 0.0f;
    ;
    S2[t1] += (dxnorm[0][t1] * x_norm[0][t1]);
    ;
    S1[t1] = 0.0f;
    ;
    S1[t1] += dxnorm[0][t1];
    ;
    d_beta[t1] = 0.0f;
    ;
    d_beta[t1] += d_output[0][t1];
    ;
    d_gamma[t1] = 0.0f;
    ;
    d_gamma[t1] += (x_norm[0][t1] * d_output[0][t1]);
    ;
    for (t2 = 1; t2 <= 29; t2++) {
      dxnorm[t2][t1] = (d_output[t2][t1] * gamma[t1]);
      ;
      S2[t1] += (dxnorm[t2][t1] * x_norm[t2][t1]);
      ;
      S1[t1] += dxnorm[t2][t1];
      ;
      d_beta[t1] += d_output[t2][t1];
      ;
      d_gamma[t1] += (x_norm[t2][t1] * d_output[t2][t1]);
      ;
    }
    dxnorm[30][t1] = (d_output[30][t1] * gamma[t1]);
    ;
    S2[t1] += (dxnorm[30][t1] * x_norm[30][t1]);
    ;
    S1[t1] += dxnorm[30][t1];
    ;
    inv[t1] = (1.0f / sqrtf(variance[t1] + 0.00001));
    ;
    d_beta[t1] += d_output[30][t1];
    ;
    d_gamma[t1] += (x_norm[30][t1] * d_output[30][t1]);
    ;
    dxnorm[31][t1] = (d_output[31][t1] * gamma[t1]);
    ;
    S2[t1] += (dxnorm[31][t1] * x_norm[31][t1]);
    ;
    S1[t1] += dxnorm[31][t1];
    ;
    d_input[0][t1] =
        (inv[t1] *
         (dxnorm[0][t1] - ((S1[t1] + (x_norm[0][t1] * S2[t1])) / ((float)32))));
    ;
    inv[t1] = (1.0f / sqrtf(variance[t1] + 0.00001));
    ;
    d_beta[t1] += d_output[31][t1];
    ;
    d_gamma[t1] += (x_norm[31][t1] * d_output[31][t1]);
    ;
    for (t2 = 32; t2 <= 61; t2++) {
      d_input[(t2 - 31)][t1] =
          (inv[t1] *
           (dxnorm[(t2 - 31)][t1] -
            ((S1[t1] + (x_norm[(t2 - 31)][t1] * S2[t1])) / ((float)32))));
      ;
      inv[t1] = (1.0f / sqrtf(variance[t1] + 0.00001));
      ;
    }
    d_input[31][t1] =
        (inv[t1] * (dxnorm[31][t1] -
                    ((S1[t1] + (x_norm[31][t1] * S2[t1])) / ((float)32))));
    ;
  }
}

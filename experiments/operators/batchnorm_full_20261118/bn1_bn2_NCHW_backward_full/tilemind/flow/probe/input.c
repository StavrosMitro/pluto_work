#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

#include <math.h>
#include <stddef.h>
void kernel(const float d_output[restrict 32][32][1024],
            const float x_norm[restrict 32][32][1024],
            const float gamma[restrict 32], const float variance[restrict 32],
            float dxnorm[restrict 32][32][1024], float d_gamma[restrict 32],
            float d_beta[restrict 32], float S1[restrict 32],
            float S2[restrict 32], float d_input[restrict 32][32][1024],
            float inv[restrict 32]) {
  int s1, s2, s3, s4, s5;
  register int l0, u0;
#pragma scop



  for (s1 = 0; s1 <= 31; s1++) {
    l0 = 0;
    u0 = 1023;


    for (s5 = l0; s5 <= u0; s5++) {
      dxnorm[0][s1][s5] = (d_output[0][s1][s5] * gamma[s1]);
      ;
    }
    S2[s1] = 0.0f;
    ;
    for (s5 = 0; s5 <= 1023; s5++) {
      S2[s1] += (dxnorm[0][s1][s5] * x_norm[0][s1][s5]);
      ;
    }
    S1[s1] = 0.0f;
    ;
    for (s5 = 0; s5 <= 1023; s5++) {
      S1[s1] += dxnorm[0][s1][s5];
      ;
    }
    d_beta[s1] = 0.0f;
    ;
    for (s5 = 0; s5 <= 1023; s5++) {
      d_beta[s1] += d_output[0][s1][s5];
      ;
    }
    d_gamma[s1] = 0.0f;
    ;
    for (s5 = 0; s5 <= 1023; s5++) {
      d_gamma[s1] += (x_norm[0][s1][s5] * d_output[0][s1][s5]);
      ;
    }
    for (s2 = 1; s2 <= 29; s2++) {
      l0 = 0;
      u0 = 1023;


      for (s5 = l0; s5 <= u0; s5++) {
        dxnorm[s2][s1][s5] = (d_output[s2][s1][s5] * gamma[s1]);
        ;
      }
      for (s5 = 0; s5 <= 1023; s5++) {
        S2[s1] += (dxnorm[s2][s1][s5] * x_norm[s2][s1][s5]);
        ;
      }
      for (s5 = 0; s5 <= 1023; s5++) {
        S1[s1] += dxnorm[s2][s1][s5];
        ;
      }
      for (s5 = 0; s5 <= 1023; s5++) {
        d_beta[s1] += d_output[s2][s1][s5];
        ;
      }
      for (s5 = 0; s5 <= 1023; s5++) {
        d_gamma[s1] += (x_norm[s2][s1][s5] * d_output[s2][s1][s5]);
        ;
      }
    }
    l0 = 0;
    u0 = 1023;


    for (s5 = l0; s5 <= u0; s5++) {
      dxnorm[30][s1][s5] = (d_output[30][s1][s5] * gamma[s1]);
      ;
    }
    for (s5 = 0; s5 <= 1023; s5++) {
      S2[s1] += (dxnorm[30][s1][s5] * x_norm[30][s1][s5]);
      ;
    }
    for (s5 = 0; s5 <= 1023; s5++) {
      S1[s1] += dxnorm[30][s1][s5];
      ;
    }
    inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
    ;
    for (s5 = 0; s5 <= 1023; s5++) {
      d_beta[s1] += d_output[30][s1][s5];
      ;
    }
    for (s5 = 0; s5 <= 1023; s5++) {
      d_gamma[s1] += (x_norm[30][s1][s5] * d_output[30][s1][s5]);
      ;
    }
    l0 = 0;
    u0 = 1023;


    for (s5 = l0; s5 <= u0; s5++) {
      dxnorm[31][s1][s5] = (d_output[31][s1][s5] * gamma[s1]);
      ;
    }
    for (s5 = 0; s5 <= 1023; s5++) {
      S2[s1] += (dxnorm[31][s1][s5] * x_norm[31][s1][s5]);
      ;
    }
    for (s5 = 0; s5 <= 1023; s5++) {
      S1[s1] += dxnorm[31][s1][s5];
      ;
    }
    l0 = 0;
    u0 = 1023;


    for (s5 = l0; s5 <= u0; s5++) {
      d_input[0][s1][s5] =
          (inv[s1] *
           (dxnorm[0][s1][s5] -
            ((S1[s1] + (x_norm[0][s1][s5] * S2[s1])) / ((float)32768))));
      ;
    }
    inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
    ;
    for (s5 = 0; s5 <= 1023; s5++) {
      d_beta[s1] += d_output[31][s1][s5];
      ;
    }
    for (s5 = 0; s5 <= 1023; s5++) {
      d_gamma[s1] += (x_norm[31][s1][s5] * d_output[31][s1][s5]);
      ;
    }
    for (s2 = 32; s2 <= 61; s2++) {
      l0 = 0;
      u0 = 1023;


      for (s5 = l0; s5 <= u0; s5++) {
        d_input[(s2 - 31)][s1][s5] =
            (inv[s1] * (dxnorm[(s2 - 31)][s1][s5] -
                        ((S1[s1] + (x_norm[(s2 - 31)][s1][s5] * S2[s1])) /
                         ((float)32768))));
        ;
      }
      inv[s1] = (1.0f / sqrtf(variance[s1] + 0.00001));
      ;
    }
    l0 = 0;
    u0 = 1023;


    for (s5 = l0; s5 <= u0; s5++) {
      d_input[31][s1][s5] =
          (inv[s1] *
           (dxnorm[31][s1][s5] -
            ((S1[s1] + (x_norm[31][s1][s5] * S2[s1])) / ((float)32768))));
      ;
    }
  }

#pragma endscop
}

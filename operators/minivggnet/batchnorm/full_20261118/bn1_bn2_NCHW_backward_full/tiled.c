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
void kernel(const float d_output[restrict 32][32][1024],
            const float x_norm[restrict 32][32][1024],
            const float gamma[restrict 32], const float variance[restrict 32],
            float dxnorm[restrict 32][32][1024], float d_gamma[restrict 32],
            float d_beta[restrict 32], float S1[restrict 32],
            float S2[restrict 32], float d_input[restrict 32][32][1024],
            float inv[restrict 32]) {
  int s1, s2, s3, s4, s5;
  register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
  register int lbv, ubv;
  for (t2 = 0; t2 <= 15; t2++) {
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        dxnorm[0][t5][t7] = (d_output[0][t5][t7] * gamma[t5]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      S2[t5] = 0.0f;
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        S2[t5] += (dxnorm[0][t5][t7] * x_norm[0][t5][t7]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      S1[t5] = 0.0f;
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        S1[t5] += dxnorm[0][t5][t7];
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      d_beta[t5] = 0.0f;
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        d_beta[t5] += d_output[0][t5][t7];
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      d_gamma[t5] = 0.0f;
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        d_gamma[t5] += (x_norm[0][t5][t7] * d_output[0][t5][t7]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 1; t7 <= 29; t7++) {
        for (t9 = 0; t9 <= 1023; t9++) {
          dxnorm[t7][t5][t9] = (d_output[t7][t5][t9] * gamma[t5]);
          ;
        }
        for (t9 = 0; t9 <= 1023; t9++) {
          S2[t5] += (dxnorm[t7][t5][t9] * x_norm[t7][t5][t9]);
          ;
        }
        for (t9 = 0; t9 <= 1023; t9++) {
          S1[t5] += dxnorm[t7][t5][t9];
          ;
        }
        for (t9 = 0; t9 <= 1023; t9++) {
          d_beta[t5] += d_output[t7][t5][t9];
          ;
        }
        for (t9 = 0; t9 <= 1023; t9++) {
          d_gamma[t5] += (x_norm[t7][t5][t9] * d_output[t7][t5][t9]);
          ;
        }
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        dxnorm[30][t5][t7] = (d_output[30][t5][t7] * gamma[t5]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        S2[t5] += (dxnorm[30][t5][t7] * x_norm[30][t5][t7]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        S1[t5] += dxnorm[30][t5][t7];
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        d_beta[t5] += d_output[30][t5][t7];
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        d_gamma[t5] += (x_norm[30][t5][t7] * d_output[30][t5][t7]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        dxnorm[31][t5][t7] = (d_output[31][t5][t7] * gamma[t5]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        S2[t5] += (dxnorm[31][t5][t7] * x_norm[31][t5][t7]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        S1[t5] += dxnorm[31][t5][t7];
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        d_input[0][t5][t7] =
            (inv[t5] *
             (dxnorm[0][t5][t7] -
              ((S1[t5] + (x_norm[0][t5][t7] * S2[t5])) / ((float)32768))));
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
      ;
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        d_beta[t5] += d_output[31][t5][t7];
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        d_gamma[t5] += (x_norm[31][t5][t7] * d_output[31][t5][t7]);
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 32; t7 <= 61; t7++) {
        for (t9 = 0; t9 <= 1023; t9++) {
          d_input[t7 - 31][t5][t9] =
              (inv[t5] * (dxnorm[t7 - 31][t5][t9] -
                          ((S1[t5] + (x_norm[t7 - 31][t5][t9] * S2[t5])) /
                           ((float)32768))));
          ;
        }
        inv[t5] = (1.0f / sqrtf(variance[t5] + 0.00001));
        ;
      }
    }
    for (t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (t7 = 0; t7 <= 1023; t7++) {
        d_input[31][t5][t7] =
            (inv[t5] *
             (dxnorm[31][t5][t7] -
              ((S1[t5] + (x_norm[31][t5][t7] * S2[t5])) / ((float)32768))));
        ;
      }
    }
  }
}

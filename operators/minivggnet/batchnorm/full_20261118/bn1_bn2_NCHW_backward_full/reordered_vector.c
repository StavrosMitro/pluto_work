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
  int t1, t2, t3, t4, t5;
  register int lbv, ubv;
  for (t1 = 0; t1 <= 31; t1++) {
    lbv = 0;
    ubv = 1023;
#pragma ivdep
#pragma vector always
    for (t5 = lbv; t5 <= ubv; t5++) {
      dxnorm[0][t1][t5] = (d_output[0][t1][t5] * gamma[t1]);
      ;
    }
    S2[t1] = 0.0f;
    ;
    for (t5 = 0; t5 <= 1023; t5++) {
      S2[t1] += (dxnorm[0][t1][t5] * x_norm[0][t1][t5]);
      ;
    }
    S1[t1] = 0.0f;
    ;
    for (t5 = 0; t5 <= 1023; t5++) {
      S1[t1] += dxnorm[0][t1][t5];
      ;
    }
    d_beta[t1] = 0.0f;
    ;
    for (t5 = 0; t5 <= 1023; t5++) {
      d_beta[t1] += d_output[0][t1][t5];
      ;
    }
    d_gamma[t1] = 0.0f;
    ;
    for (t5 = 0; t5 <= 1023; t5++) {
      d_gamma[t1] += (x_norm[0][t1][t5] * d_output[0][t1][t5]);
      ;
    }
    for (t2 = 1; t2 <= 29; t2++) {
      lbv = 0;
      ubv = 1023;
#pragma ivdep
#pragma vector always
      for (t5 = lbv; t5 <= ubv; t5++) {
        dxnorm[t2][t1][t5] = (d_output[t2][t1][t5] * gamma[t1]);
        ;
      }
      for (t5 = 0; t5 <= 1023; t5++) {
        S2[t1] += (dxnorm[t2][t1][t5] * x_norm[t2][t1][t5]);
        ;
      }
      for (t5 = 0; t5 <= 1023; t5++) {
        S1[t1] += dxnorm[t2][t1][t5];
        ;
      }
      for (t5 = 0; t5 <= 1023; t5++) {
        d_beta[t1] += d_output[t2][t1][t5];
        ;
      }
      for (t5 = 0; t5 <= 1023; t5++) {
        d_gamma[t1] += (x_norm[t2][t1][t5] * d_output[t2][t1][t5]);
        ;
      }
    }
    lbv = 0;
    ubv = 1023;
#pragma ivdep
#pragma vector always
    for (t5 = lbv; t5 <= ubv; t5++) {
      dxnorm[30][t1][t5] = (d_output[30][t1][t5] * gamma[t1]);
      ;
    }
    for (t5 = 0; t5 <= 1023; t5++) {
      S2[t1] += (dxnorm[30][t1][t5] * x_norm[30][t1][t5]);
      ;
    }
    for (t5 = 0; t5 <= 1023; t5++) {
      S1[t1] += dxnorm[30][t1][t5];
      ;
    }
    inv[t1] = (1.0f / sqrtf(variance[t1] + 0.00001));
    ;
    for (t5 = 0; t5 <= 1023; t5++) {
      d_beta[t1] += d_output[30][t1][t5];
      ;
    }
    for (t5 = 0; t5 <= 1023; t5++) {
      d_gamma[t1] += (x_norm[30][t1][t5] * d_output[30][t1][t5]);
      ;
    }
    lbv = 0;
    ubv = 1023;
#pragma ivdep
#pragma vector always
    for (t5 = lbv; t5 <= ubv; t5++) {
      dxnorm[31][t1][t5] = (d_output[31][t1][t5] * gamma[t1]);
      ;
    }
    for (t5 = 0; t5 <= 1023; t5++) {
      S2[t1] += (dxnorm[31][t1][t5] * x_norm[31][t1][t5]);
      ;
    }
    for (t5 = 0; t5 <= 1023; t5++) {
      S1[t1] += dxnorm[31][t1][t5];
      ;
    }
    lbv = 0;
    ubv = 1023;
#pragma ivdep
#pragma vector always
    for (t5 = lbv; t5 <= ubv; t5++) {
      d_input[0][t1][t5] =
          (inv[t1] *
           (dxnorm[0][t1][t5] -
            ((S1[t1] + (x_norm[0][t1][t5] * S2[t1])) / ((float)32768))));
      ;
    }
    inv[t1] = (1.0f / sqrtf(variance[t1] + 0.00001));
    ;
    for (t5 = 0; t5 <= 1023; t5++) {
      d_beta[t1] += d_output[31][t1][t5];
      ;
    }
    for (t5 = 0; t5 <= 1023; t5++) {
      d_gamma[t1] += (x_norm[31][t1][t5] * d_output[31][t1][t5]);
      ;
    }
    for (t2 = 32; t2 <= 61; t2++) {
      lbv = 0;
      ubv = 1023;
#pragma ivdep
#pragma vector always
      for (t5 = lbv; t5 <= ubv; t5++) {
        d_input[(t2 - 31)][t1][t5] =
            (inv[t1] * (dxnorm[(t2 - 31)][t1][t5] -
                        ((S1[t1] + (x_norm[(t2 - 31)][t1][t5] * S2[t1])) /
                         ((float)32768))));
        ;
      }
      inv[t1] = (1.0f / sqrtf(variance[t1] + 0.00001));
      ;
    }
    lbv = 0;
    ubv = 1023;
#pragma ivdep
#pragma vector always
    for (t5 = lbv; t5 <= ubv; t5++) {
      d_input[31][t1][t5] =
          (inv[t1] *
           (dxnorm[31][t1][t5] -
            ((S1[t1] + (x_norm[31][t1][t5] * S2[t1])) / ((float)32768))));
      ;
    }
  }
}
